#include "PlayerCharacter.h"
#include "NiagaraFunctionLibrary.h"
#include "Camera/CameraComponent.h"
#include "FightSong/GameCore/MyGameModeBase.h"
#include "FightSong/Components/HealthComponent.h"
#include "FightSong/GameCore/Attack/AttackLibrary.h"
#include "FightSong/Sound/MusicSubSystem.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"

APlayerCharacter::APlayerCharacter()
{
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
    SpringArm->SetupAttachment(RootComponent);
    SpringArm->TargetArmLength = 400.f;
    SpringArm->bUsePawnControlRotation = true;
    SpringArm->bEnableCameraLag = true;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(SpringArm);
    Camera->bUsePawnControlRotation = false;
}

void APlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    HealthComp->OnHealthChanged.RemoveDynamic(this, &ABaseCharacter::HandleHealthChanged);
    HealthComp->OnHealthChanged.AddDynamic(this, &APlayerCharacter::HandleHealthChanged);
    OnTakeAnyDamage.AddDynamic(this, &APlayerCharacter::HandleAnyDamage);
    AnimInst->OnMontageEnded.AddDynamic(this, &APlayerCharacter::OnMontageEnded);
}

void APlayerCharacter::HandleAnyDamage(AActor* DamagedActor, float Damage,
    const UDamageType* DamageType, AController* EventInstigator, AActor* DamageCauser)
{
    if (HealthComp->bIsDead) return;
    if (bIsKnockBack) return;
    if (!DamageCauser) return;
    if (bIsEvade) return;

    GetGameInstance()->GetSubsystem<UMusicSubSystem>()->PlaySFXAtLocation(HitSound, GetActorLocation());
    FVector LookDir = (DamageCauser->GetActorLocation() - GetActorLocation()).GetSafeNormal();
    LookDir.Z = 0.f;
    SetActorRotation(LookDir.Rotation());
    enterKnockBackState();
}

void APlayerCharacter::enterKnockBackState()
{
    bIsKnockBack = true;
    bIsAttacking = false;
    AnimInst->Montage_Play(KnockBackMontage);
}

void APlayerCharacter::Tick(float DeltaTime)
{
    // UE_LOG(LogTemp, Warning, TEXT("KnockBack: %s, Evade: %s, Attacking: %s, MaxSpeed: %f"),
    // bIsKnockBack ? TEXT("true") : TEXT("false"),
    // bIsEvade ? TEXT("true") : TEXT("false"),
    // bIsAttacking ? TEXT("true") : TEXT("false"),
    // GetCharacterMovement()->MaxWalkSpeed);
    
    if (bIsEvade && EvadeCurve)
    {
        EvadeElapsed += DeltaTime;
        float Alpha = EvadeElapsed / EvadeDuration;
        float CurveValue = EvadeCurve->GetFloatValue(Alpha);
        
        UE_LOG(LogTemp, Warning, TEXT("Alpha: %f, CurveValue: %f"), Alpha, CurveValue);
        
        MoveSpeed = OriginMoveSpeed * CurveValue;
        GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;

        // 고정된 방향으로 직접 이동
        AddMovementInput(EvadeDirection, 1.0f);
    }

    Super::Tick(DeltaTime);

    if (bIsKnockBack) return;
    if (bIsExecuting) return;
    if (bIsAttacking) return;
    ResultMoveOffset(DeltaTime); // 대쉬 중엔 일반 이동 스킵
}

void APlayerCharacter::OnAttackHit(UFMODEvent* HitSFX, float ShakeScale, UNiagaraSystem* HitVFX, float Damage)
{
    Super::OnAttackHit(HitSFX, ShakeScale, HitVFX, Damage);
    if (isReached)
    {
        AMyGameModeBase* GM = Cast<AMyGameModeBase>(GetWorld()->GetAuthGameMode());
        if (GM) GM->startScoreFeed(EScoreFeedType::Beat, 10);
    }
}

void APlayerCharacter::HandleDeath()
{
    Super::HandleDeath();
    DisableInput(Cast<APlayerController>(GetController()));
    InputDirection = FVector::ZeroVector;
    if (AMyGameModeBase* Gm = Cast<AMyGameModeBase>(GetWorld()->GetAuthGameMode()))
    {
        Gm->StartGameEnd();
    }
    AnimInst->Montage_Play(PlayerDeathMontage);
}

void APlayerCharacter::HandleHealthChanged(float NewHealth, float MaxHealth)
{
    Super::HandleHealthChanged(NewHealth, MaxHealth);
    if (AMyGameModeBase* Gm = Cast<AMyGameModeBase>(GetWorld()->GetAuthGameMode()))
    {
        Gm->OnPlayerHitted.Broadcast(HealthComp->CurrentHealth, HealthComp->MaxHealth);
    }
}

void APlayerCharacter::OnKnockBackEnded()
{
    bIsKnockBack = false;
}

void APlayerCharacter::OnEvadeEnded()
{
    bIsEvade = false;
    MoveSpeed = OriginMoveSpeed;
    GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;
}

void APlayerCharacter::TryExecution()
{
    if (bIsExecuting || bIsAttacking || bIsEvade) return;

    ABaseNearEnemy* Target = FindExecutableTarget();
    if (!Target) return;

    StartExecution(Target);
}

ABaseNearEnemy* APlayerCharacter::FindExecutableTarget() const
{
    ABaseNearEnemy* Best = nullptr;
    float BestDist = ExecutionRange;

    if (AMyGameModeBase* GM = Cast<AMyGameModeBase>(GetWorld()->GetAuthGameMode()))
    {
        for (ABaseNearEnemy* Enemy : GM->EnemyArray)
        {
            if (!IsValid(Enemy) || !Enemy->IsExecutable()) continue;

            const float Dist = FVector::Dist(Enemy->GetActorLocation(), GetActorLocation());
            if (Dist < BestDist)
            {
                BestDist = Dist;
                Best = Enemy;
            }
        }
    }
    return Best;
}

void APlayerCharacter::StartExecution(ABaseNearEnemy* Target)
{
    CurAttack = ExecutionAttackData;
    bIsExecuting = true;
    ExecutionTarget = Target;
    Target->bBeingExecuted = true;
    Target->state = EEnemyState::Null;            // FSM 정지
    Target->StopMovementAndClearInput();          // 아래 4단계 헬퍼

    // --- 위치 스냅: 적을 플레이어 전방 일정 거리에, 서로 마주보게 ---
    const FVector MyLoc = GetActorLocation();
    FVector ToTarget = Target->GetActorLocation() - MyLoc;
    ToTarget.Z = 0.f;
    const FVector Dir = ToTarget.GetSafeNormal();

    const FVector SnapLoc = MyLoc + Dir * 75.f;
    Target->SetActorLocation(FVector(SnapLoc.X, SnapLoc.Y, Target->GetActorLocation().Z));
    Target->SetActorRotation((-Dir).Rotation());   // 적은 플레이어를 봄
    SetActorRotation(Dir.Rotation());              // 플레이어는 적을 봄

    // --- 슬로모 연출 (게임엔드 패턴 재활용) ---
    UGameplayStatics::SetGlobalTimeDilation(this, 0.4f);
    FTimerHandle SlomoTimer;
    GetWorldTimerManager().SetTimer(SlomoTimer, [this]()
    {
        UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
    }, 0.25f, false);   // 타이머는 dilation 영향 받지 않게 실측 0.25초

    // --- 페어 몽타주 ---
    if (ExecutionMontage && AnimInst)
    {
        AnimInst->Montage_Play(ExecutionMontage);
        FOnMontageEnded End;
        End.BindUObject(this, &APlayerCharacter::OnExecutionMontageEnded);
        AnimInst->Montage_SetEndDelegate(End, ExecutionMontage);
    }

    Target->PlayExecutedReaction();   // 아래 4단계 — 적의 피처형 모션
}

void APlayerCharacter::OnExecutionMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
    bIsExecuting = false;
    if (ExecutionTarget)
    {
        ExecutionTarget->bBeingExecuted = false;   // 죽었으면 어차피 Dead 경로
        ExecutionTarget = nullptr;
    }
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAxis("LB", this, &APlayerCharacter::LBMove);
    PlayerInputComponent->BindAxis("FB", this, &APlayerCharacter::FBMove);
    PlayerInputComponent->BindAction("Attack", IE_Pressed, this, &APlayerCharacter::LAttack);
    PlayerInputComponent->BindAction("Evade", IE_Pressed, this, &APlayerCharacter::Evade);
    PlayerInputComponent->BindAction("Execution", IE_Pressed, this, &APlayerCharacter::TryExecution);
}

void APlayerCharacter::FBMove(float Value) { InputDirection.X = Value; }
void APlayerCharacter::LBMove(float Value) { InputDirection.Y = Value; }

void APlayerCharacter::Evade()
{
    if (bIsKnockBack) return;
    if (bIsEvade) return;
    if (bIsExecuting) return;
    
    bIsEvade = true;
    
    OriginMoveSpeed = MoveSpeed;
    EvadeElapsed = 0.f;

    // 시작 시 방향 고정
    FVector MoveInput = FVector(InputDirection.X, InputDirection.Y, 0.f);
    if (MoveInput.SizeSquared() > 0.1f)
    {
        const FRotator YawRot(0, GetControlRotation().Yaw, 0);
        FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
        FVector Right   = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
        EvadeDirection = (Forward * MoveInput.X + Right * MoveInput.Y).GetSafeNormal();
    }
    else
    {
        EvadeDirection = GetActorForwardVector();
    }

    // 대쉬 방향으로 회전
    SetActorRotation(EvadeDirection.Rotation());

    AnimInst->Montage_Play(EvadeMontage);
}

void APlayerCharacter::OnMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
    if (Montage == KnockBackMontage)
    {
        OnKnockBackEnded();
    }
    else if (Montage == EvadeMontage)
    {
        OnEvadeEnded();
    }
    else if (ContinuousAttackLib && Montage == ContinuousAttackLib->Montage)
    {
        if (AnimInst->GetCurrentActiveMontage() != ContinuousAttackLib->Montage)
            bIsAttacking = false;
    }
}