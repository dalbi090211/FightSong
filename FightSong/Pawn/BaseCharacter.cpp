#include "BaseCharacter.h"

#include "NiagaraFunctionLibrary.h"
#include "Components/CapsuleComponent.h"
#include "Components/WidgetComponent.h"
#include "FightSong/Components/HealthComponent.h"
#include "FightSong/GameCore/UFightSongAnimInstance.h"
#include "FightSong/GameCore/UtilLibrary.h"
#include "FightSong/Sound/MusicSubSystem.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

ABaseCharacter::ABaseCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    
    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> VFXFinder(
        TEXT("/Game/MyContents/Prefabs/Effect/StarBurst.StarBurst"));
    if (VFXFinder.Succeeded())
    {
        TelegraphVFX = VFXFinder.Object;
    }

    static ConstructorHelpers::FObjectFinder<UFMODEvent> SFXFinder(
        TEXT("/Game/FMOD/Events/SFX/Sparkle.Sparkle"));
    if (SFXFinder.Succeeded())
    {
        TelegraphSFX = SFXFinder.Object;
    }

    HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));

    HPBarWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("HPBarWidget"));
    HPBarWidget->SetupAttachment(GetCapsuleComponent());
    HPBarWidget->SetRelativeLocation(FVector(0.f, 0.f, 120.f));
    HPBarWidget->SetWidgetSpace(EWidgetSpace::Screen);

    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
    GetCapsuleComponent()->SetGenerateOverlapEvents(true);
    
    GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

    // CMC 설정
    GetCharacterMovement()->bOrientRotationToMovement = false; // 수동 회전 처리
    GetCharacterMovement()->GravityScale = 1.0f;
    GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;
    
    bUseControllerRotationYaw = false; // 이걸 false로
    GetCharacterMovement()->bOrientRotationToMovement = false; // 수동 회전 유지
}

void ABaseCharacter::BeginPlay()
{
    Super::BeginPlay();
    HPBarRef = Cast<UWBP_HPBar>(HPBarWidget->GetUserWidgetObject());
    if (HealthComp)
    {
        HealthComp->OnHealthChanged.AddDynamic(this, &ABaseCharacter::HandleHealthChanged);
        HealthComp->OnDeath.AddDynamic(this, &ABaseCharacter::HandleDeath);
    }
    AnimInst = GetMesh()->GetAnimInstance();
    if (AnimInst)
    {
        AnimInst->RootMotionMode = ERootMotionMode::RootMotionFromMontagesOnly;
        AnimInst->OnMontageEnded.AddDynamic(this, &ABaseCharacter::OnAnyMontageEnded);
    }
}

void ABaseCharacter::OnAnyMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
    if (bInterrupted)
    {
        if (UFightSongAnimInstance* FSAnim = Cast<UFightSongAnimInstance>(AnimInst))
        {
            FSAnim->CancelRhythmHold(Montage);   // ← 어떤 몽타주가 끝났는지 전달
        }
    }
}

void ABaseCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime); // CMC가 중력/이동 자동 처리
}

void ABaseCharacter::SpawnTelegraph(FName SocketName)
{
    if (TelegraphVFX)
    {
        UNiagaraFunctionLibrary::SpawnSystemAttached(
            TelegraphVFX,
            GetMesh(),
            SocketName,
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            EAttachLocation::SnapToTarget,
            /*bAutoDestroy=*/ true);
    }

    if (TelegraphSFX)
    {
        const FTransform SpawnTM = GetMesh()->DoesSocketExist(SocketName)
            ? GetMesh()->GetSocketTransform(SocketName)
            : GetActorTransform();

        UFMODBlueprintStatics::PlayEventAtLocation(
            GetWorld(), TelegraphSFX, SpawnTM, /*bAutoPlay=*/ true);
    }
}

void ABaseCharacter::StartAttackMontage(UAnimMontage* Montage)
{
    if (!Montage || !AnimInst)
    {
        return;
    }

    CurAttackMontage = Montage;

    UMusicSubSystem* Music = GetWorld()->GetGameInstance()->GetSubsystem<UMusicSubSystem>();
    if (!Music)
    {
        AnimInst->Montage_Play(Montage);
        return;
    }

    const float TimeToNextBeat = Music->GetTimeToNextBeat();
    const float BeatInterval   = Music->BeatInterval;

    // BP의 GetPlayRateArray 호출과 동일
    TArray<float> PlayRates = UUtilLibrary::GetPlayRateArray(
        Montage, FName(TEXT("Rhythm")), TimeToNextBeat, BeatInterval);

    // 첫 구간 속도는 Montage_Play에 바로 넘김 (틱 오차 없음)
    const float InitialRate = PlayRates.IsValidIndex(0) ? PlayRates[0] : 1.f;
    AnimInst->Montage_Play(Montage, InitialRate);

    // 이후 구간은 AnimInstance가 Rhythm 노티파이마다 소비
    Cast<UFightSongAnimInstance>(AnimInst)->SetPlayRates(PlayRates);
}

void ABaseCharacter::ResultMoveOffset(float DeltaTime)
{
    if (!InputDirection.IsNearlyZero())
    {
        const FRotator YawRot(0, GetControlRotation().Yaw, 0);
        const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
        const FVector Right   = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
        
        const FVector WorldMoveDir = (Forward * InputDirection.X + Right * InputDirection.Y).GetSafeNormal();

        // CMC에 이동 입력
        AddMovementInput(WorldMoveDir, MoveSpeed / GetCharacterMovement()->MaxWalkSpeed);

        // 회전
        const FRotator TargetRot = WorldMoveDir.Rotation();
        const FRotator NewRot = FMath::RInterpTo(GetActorRotation(),
                                                  FRotator(0, TargetRot.Yaw, 0),
                                                  DeltaTime, RotSpeed);
        SetActorRotation(NewRot);
    }
    else
    {
        CurrentVelocity = FVector::ZeroVector;
    }
}

void ABaseCharacter::LookAtTarget(FVector TargetPoint, float Lerp)
{
    FVector ToTarget = TargetPoint - GetMesh()->GetComponentLocation();
    FRotator LookAtRotation = FRotator(0, ToTarget.Rotation().Yaw, 0);
    
    FQuat NewRot = FQuat::Slerp(GetMesh()->GetRelativeRotation().Quaternion(), 
            LookAtRotation.Quaternion(), 
            Lerp);
    GetMesh()->SetRelativeRotation(NewRot);
}

void ABaseCharacter::HandleHealthChanged(float NewHealth, float MaxHealth)
{
    if (HPBarRef)
        HPBarRef->HPBar->SetPercent(NewHealth / MaxHealth);
}

void ABaseCharacter::HandleDeath()
{
}

void ABaseCharacter::PlayHitReaction(EHitReactionType ReactionType)
{
    LastHitReactionType = ReactionType;
    if (HealthComp && HealthComp->bIsDead)
    {
        return;
    }
    
    if (ReactionType == EHitReactionType::None || !AnimInst)
    {
        return;
    }

    TObjectPtr<UAnimMontage>* Found = HitReactionMontages.Find(ReactionType);
    if (!Found || !*Found)
    {
        return;   // 매핑 안 된 타입 → 반응 없음 (의도된 동작)
    }

    AnimInst->StopAllMontages(0.0f);
    AnimInst->Montage_Play(*Found);
}

void ABaseCharacter::OnAttackHit(UFMODEvent* HitSFX, float ShakeScale, UNiagaraSystem* HitVFX, float Damage)
{
    TArray<FHitResult> Hits;	
    FVector Start = GetActorLocation();
    FVector End = Start + GetActorForwardVector() * 150.f;
    isReached = false;

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    if (GetWorld()->SweepMultiByChannel(Hits, Start, End,
        FQuat::Identity, ECC_Pawn,
        FCollisionShape::MakeSphere(AtkCheckRadius), Params))
    {
        for (FHitResult& Hit : Hits)
        {
            AActor* HitActor = Hit.GetActor();
            if (!IsValid(HitActor)) continue;
            
            FVector ToHit = (Hit.GetActor()->GetActorLocation() - GetActorLocation()).GetSafeNormal();
            float Dot = FVector::DotProduct(GetActorForwardVector(), ToHit);
            if (Dot < 0.f) continue;
            
            if (ABaseCharacter* HitChar = Cast<ABaseCharacter>(Hit.GetActor()))
            {
                isReached = true;
                LastHitLocation = Hit.ImpactPoint;
                LastHitNormal = -Hit.ImpactNormal;

                HitChar->PlayHitReaction(CurAttack ? CurAttack->HitReactionType
                                   : EHitReactionType::Light);

                const float FinalDamage = (Damage >= 0.f) ? Damage
                        : (CurAttack ? CurAttack->Damage : 1.f);

                UGameplayStatics::ApplyDamage(Hit.GetActor(), FinalDamage,
                    GetController(), this, UDamageType::StaticClass());
            }
        }
    }
    
    if (isReached)
    {
        if (isReached)
        {
            if (HitSFX)
            {
                UFMODBlueprintStatics::PlayEventAtLocation(GetWorld(),
                    HitSFX, FTransform(LastHitLocation), true);
            }
            if (HitVFX)
            {
                UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),
                    HitVFX, LastHitLocation, LastHitNormal.Rotation());
            }
            if (HitCameraShake)
            {
                UGameplayStatics::PlayWorldCameraShake(GetWorld(), HitCameraShake,
                    LastHitLocation, 0.f, 2000.f, ShakeScale);
            }   

            // 기존 히트스톱
            GetWorld()->GetWorldSettings()->SetTimeDilation(0.7f);
        }
        
        GetWorld()->GetWorldSettings()->SetTimeDilation(0.7f);
        
        FTimerHandle HitStopTimer;
        GetWorldTimerManager().SetTimer(HitStopTimer, [this]()
        {
            GetWorld()->GetWorldSettings()->SetTimeDilation(1.f);
        }, 0.03f, false);
    }
}