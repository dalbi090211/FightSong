#include "BaseNearEnemy.h"

#include "NiagaraFunctionLibrary.h"
#include "FightSong/GameCore/MyGameModeBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "FightSong/Pawn/PlayerCore/PlayerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/WidgetComponent.h"
#include "FightSong/GameCore/WBP_KeyPrompt.h"
#include "Kismet/GameplayStatics.h"

ABaseNearEnemy::ABaseNearEnemy()
{
	GetCharacterMovement()->bRunPhysicsWithNoController = true;
	
	// 생성자 — HPBar보다 위에
	PromptWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("PromptWidget"));
	PromptWidget->SetupAttachment(GetCapsuleComponent());
	PromptWidget->SetRelativeLocation(FVector(0.f, 0.f, 160.f));   // HP바(120)보다 위
	PromptWidget->SetWidgetSpace(EWidgetSpace::Screen);
	PromptWidget->SetVisibility(false);   // 기본 숨김
}

void ABaseNearEnemy::PlayExecutedReaction()
{
	if (ExecutedReactionMontage && AnimInst)
	{
		HidePrompt();
	
		// --- 논리적 제외: 즉시 ---
		state = EEnemyState::Dead;          // FSM 정지 (switch에 Dead 케이스 추가, 아무것도 안 함)
		bIsAttacking = false;
		InputDirection = FVector::ZeroVector;
		HPBarWidget->SetVisibility(false);
		
		AnimInst->StopAllMontages(0.f);
		AnimInst->Montage_Play(ExecutedReactionMontage);
	}
}

void ABaseNearEnemy::StopMovementAndClearInput()
{
	InputDirection = FVector::ZeroVector;
	bIsAttacking = false;
}

void ABaseNearEnemy::BeginPlay()
{
	Super::BeginPlay();
	PC = GetWorld()->GetFirstPlayerController();
	setRotateToTarget();
	
	for (UMaterialInstanceDynamic* Mat : DissolveMats)
	{
		if (Mat) Mat->SetScalarParameterValue(TEXT("DissolveAmount"), 1.f);
	}
	
	PromptRef = Cast<UWBP_KeyPrompt>(PromptWidget->GetUserWidgetObject());

	// 스폰 중 보호: 충돌 끄기 (생성 중인 적이 맞거나 길을 막지 않게)
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SpawnElapsed = -FMath::FRandRange(0.f, 0.8f);
	state = EEnemyState::Spawning;

	// 등장 입자 — 사망 것 재활용
	if (DeathSparkleVFX)
	{
		UNiagaraComponent* NC = UNiagaraFunctionLibrary::SpawnSystemAttached(
			DeathSparkleVFX, GetMesh(), NAME_None,
			FVector::ZeroVector, FRotator::ZeroRotator,
			EAttachLocation::SnapToTarget, true);
		if (NC)
		{
			UNiagaraFunctionLibrary::OverrideSystemUserVariableSkeletalMeshComponent(
				NC, TEXT("SkeletalMesh"), GetMesh());
		}
	}
	
	//본체
	for (int32 i = 0; i < GetMesh()->GetNumMaterials(); ++i)
	{
		if (UMaterialInstanceDynamic* Mat = GetMesh()->CreateAndSetMaterialInstanceDynamic(i))
		{
			DissolveMats.Add(Mat);
		}
	}

	//아웃라인 (GetMesh 자식 순회)
	TArray<USceneComponent*> MeshChildren;
	GetMesh()->GetChildrenComponents(false, MeshChildren);
	for (USceneComponent* Child : MeshChildren)
	{
		if (USkeletalMeshComponent* OutlineComp = Cast<USkeletalMeshComponent>(Child))
		{
			for (int32 i = 0; i < OutlineComp->GetNumMaterials(); ++i)
			{
				if (UMaterialInstanceDynamic* Mat = OutlineComp->CreateAndSetMaterialInstanceDynamic(i))
				{
					DissolveMats.Add(Mat);
				}
			}
		}
	}
}

void ABaseNearEnemy::AttackPunch()
{
	FVector SocketLocation = GetMesh()->GetSocketLocation(FName("HandGrip_R"));
	FQuat SocketRotation = GetMesh()->GetSocketQuaternion(FName("HandGrip_R"));

	FCollisionShape Sphere = FCollisionShape::MakeSphere(15.f); // 주먹 크기

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->SweepSingleByChannel(
		Hit,
		SocketLocation,
		SocketLocation, // 이동 없이 제자리 체크
		SocketRotation,
		ECC_Pawn,
		Sphere,
		Params
	);

	if (bHit)
	{
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(Hit.GetActor()))
		{
			if (Player->bIsEvade) return;
			Player->PlayHitReaction(CurAttack->HitReactionType);
			UGameplayStatics::ApplyDamage(
				Player,
				CurAttack->Damage,
				GetController(),
				this,
				UDamageType::StaticClass()
			);
		}
	}
}

void ABaseNearEnemy::ResultMoveOffset(float DeltaTime)
{
	if (!InputDirection.IsNearlyZero())
	{
		// 이동 필요할 때 Walking 모드로 강제 설정
		if (GetCharacterMovement()->MovementMode == MOVE_None)
		{
			GetCharacterMovement()->SetMovementMode(MOVE_Walking);
		}

		FVector WorldMoveDir = InputDirection.GetSafeNormal();
		WorldMoveDir.Z = 0.f;

		FVector LocalDir = GetActorRotation().UnrotateVector(WorldMoveDir);
		MoveForward = LocalDir.X;
		MoveRight = LocalDir.Y;

		GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;
		AddMovementInput(WorldMoveDir, 1.0f);
	}
	else
	{
		MoveForward = 0.f;
		MoveRight = 0.f;
		CurrentVelocity = FVector::ZeroVector;
	}
}

void ABaseNearEnemy::HandleDeath()
{
	
	Super::HandleDeath();
	HidePrompt();
	
	// --- 논리적 제외: 즉시 ---
	state = EEnemyState::Dead;          // FSM 정지 (switch에 Dead 케이스 추가, 아무것도 안 함)
	bIsAttacking = false;
	InputDirection = FVector::ZeroVector;

	// 게임모드 탐색에서 제외 — 타겟팅이 죽은 적을 잡지 않도록
	if (AMyGameModeBase* GM = Cast<AMyGameModeBase>(GetWorld()->GetAuthGameMode()))
	{
		GM->EnemyArray.Remove(this);
		GM->CheckClear();
	}

	// 충돌 제외 — 시체가 플레이어 이동/공격 판정을 막지 않도록
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetActorEnableCollision(false);
	HPBarWidget->SetVisibility(false);

	// --- 연출: 사망 몽타주 재생 ---
	UAnimMontage* DeathMontage = GetDeathMontage();   // 아래 2번
	if (DeathMontage && AnimInst)
	{
		AnimInst->StopAllMontages(0.f);
		AnimInst->Montage_Play(DeathMontage);

		FOnMontageEnded EndDelegate;
		EndDelegate.BindUObject(this, &ABaseNearEnemy::OnDeathMontageEnded);
		AnimInst->Montage_SetEndDelegate(EndDelegate, DeathMontage);
	}
	else
	{
		StartDissolve();   // 몽타주 없으면 바로 연기 연출로
	}
}

void ABaseNearEnemy::OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	GetMesh()->bPauseAnims = true;
	StartDissolve();
}

UAnimMontage* ABaseNearEnemy::GetDeathMontage() const
{
	if (LastHitReactionType == EHitReactionType::Execution && ExecutionDeathMontage)
	{
		return ExecutionDeathMontage;
	}
	return NormalDeathMontage;
}

void ABaseNearEnemy::StartDissolve()
{
	if (bDissolving) return;
	bDissolving = true;
	DissolveElapsed = 0.f;

	if (DeathSparkleVFX)
	{
		UNiagaraComponent* NC = UNiagaraFunctionLibrary::SpawnSystemAttached(
			DeathSparkleVFX, GetMesh(), NAME_None,
			FVector::ZeroVector, FRotator::ZeroRotator,
			EAttachLocation::SnapToTarget, /*bAutoDestroy=*/true);

		if (NC)
		{
			UNiagaraFunctionLibrary::OverrideSystemUserVariableSkeletalMeshComponent(
				NC, TEXT("SkeletalMesh"), GetMesh());
		}
	}
}


void ABaseNearEnemy::HandleHealthChanged(float NewHealth, float MaxHealth)
{
	if (state == EEnemyState::Spawning) return;
	if (HealthComp && HealthComp->bIsDead)
	{
		Super::HandleHealthChanged(NewHealth, MaxHealth);   // HP바 갱신만
		return;
	}
	if (bBeingExecuted) 
	{
		Super::HandleHealthChanged(NewHealth, MaxHealth);   // HP 갱신만, Hitted 전이 금지
		return;
	}
	if (!bExecutablePrompt && MaxHealth > 0.f
	&& (NewHealth / MaxHealth) <= ExecutableHealthRatio)
	{
		bExecutablePrompt = true;
		ShowPrompt(true);   // E 배지
	}
	EnterHittedMove();
	InputDirection = FVector::ZeroVector;
	Super::HandleHealthChanged(NewHealth, MaxHealth);
}

void ABaseNearEnemy::FollowMove(float DeltaTime)
{
	FVector PlayerLocation = PC->GetPawn()->GetActorLocation();
	FVector MyLocation = GetActorLocation();
	float Distance = FVector::Distance(PlayerLocation, MyLocation);

	if (Distance <= ViewMinRadius)
	{
		SetIdle();
		return;
	}
	InputDirection = PlayerLocation - MyLocation;
	setRotateToTarget(DeltaTime);
}

void ABaseNearEnemy::TeaBaggingMove(float DeltaTime)
{
	setRotateToTarget(DeltaTime);
	AnimInst->Montage_Play(TeaBaggingMontage);
	state = EEnemyState::Null;
}

void ABaseNearEnemy::WatchingMove(float DeltaTime)
{
	if (StateChangeTimer <= 0.f)
	{
		SetIdle();
		return;
	}
	StateChangeTimer -= DeltaTime;
}

void ABaseNearEnemy::EnterFoolMove()
{
	MoveSpeed = FoolMoveSpeed;
	FVector PlayerLocation = PC->GetPawn()->GetActorLocation();
	FVector MyLocation = GetActorLocation();

	// 플레이어 기준 현재 각도
	FVector ToMe = (MyLocation - PlayerLocation);
	ToMe.Z = 0.f;
	float CurrentAngle = FMath::Atan2(ToMe.Y, ToMe.X);

	// 오차범위 포함한 반경
	float Radius = FoolMoveRadius + FMath::FRandRange(-50.f, 50.f);

	// 플레이어 방향(CurrentAngle + PI)을 제외한 랜덤 각도
	// 제외 범위: ±45도 (0.785 rad)
	const float ExcludeRange = PI * 0.25f;
	float RandomAngle;
	do {
		RandomAngle = FMath::FRandRange(0.f, 2.f * PI);
	} while (FMath::Abs(FMath::FindDeltaAngleRadians(RandomAngle, CurrentAngle + PI)) < ExcludeRange);

	// 목표점
	FVector TargetPoint = PlayerLocation + FVector(FMath::Cos(RandomAngle), FMath::Sin(RandomAngle), 0.f) * Radius;
	FVector MoveDir = (TargetPoint - MyLocation);
	MoveDir.Z = 0.f;
	FoolTargetRot = MoveDir.GetSafeNormal().Rotation();

	StateChangeTimer = FMath::FRandRange(1.f, 2.f);
	state = EEnemyState::FoolMove;
}

void ABaseNearEnemy::setRotateToTarget()
{
	FVector PlayerLocation = PC->GetPawn()->GetActorLocation();
	FVector Direction = (PlayerLocation - GetActorLocation());
	Direction.Z = 0.f;

	FRotator TargetRot = Direction.GetSafeNormal().Rotation();
	SetActorRotation(FRotator(0, TargetRot.Yaw, 0));
}

void ABaseNearEnemy::setRotateToTarget(float DeltaTime)
{
	FVector PlayerLocation = PC->GetPawn()->GetActorLocation();
	FVector Direction = (PlayerLocation - GetActorLocation());
	Direction.Z = 0.f;

	FRotator TargetRot = Direction.GetSafeNormal().Rotation();
	FRotator NewRot = FMath::RInterpTo(GetActorRotation(),
						 FRotator(0, TargetRot.Yaw, 0),
						 DeltaTime, RotSpeed);
	SetActorRotation(NewRot);
}

void ABaseNearEnemy::EnterFollowMove()
{
	MoveSpeed = FollowMoveSpeed;
	state = EEnemyState::Follow;
}

void ABaseNearEnemy::EnterWatchingMove()
{
	StateChangeTimer = FMath::FRandRange(1.f, 2.f);
	state = EEnemyState::Watching;
}

void ABaseNearEnemy::EnterAttackMove()
{
	if (state == EEnemyState::Spawning || state == EEnemyState::Dead || HealthComp->bIsDead)
	{
		return;   // 스폰 중·사망한 적은 공격 지명 무시
	}
	
	setRotateToTarget();
	StateChangeTimer = 0.f;
	state = EEnemyState::Attack;
	PlayAttackMontage();
	
	canAttack = false;	//나중에 attackend같은 virtual override 함수 만들어서 정의
	AttackCoolTime = 0.f;
}

void ABaseNearEnemy::EnterHittedMove()
{
	StateChangeTimer = 0.f;
	state = EEnemyState::Hitted;
	bIsAttacking = false;
	bIsHitting = true;
}

void ABaseNearEnemy::OutHittedMove()
{
	bIsHitting = false;
}

bool ABaseNearEnemy::checkPlayerFollow()
{
	FVector PlayerLocation = PC->GetPawn()->GetActorLocation();
	FVector MyLocation = GetActorLocation();
	float Distance = FVector::Distance(PlayerLocation, MyLocation);
	
	if (ViewMaxRadius < Distance)
	{
		EnterFollowMove();
		return true;
	}
	else return false;
}

void ABaseNearEnemy::HittedMove(float DeltaTime)
{
	if (StateChangeTimer > HittedWait)
	{
		OutHittedMove();
		SetIdle();
		return;
	}
	StateChangeTimer += DeltaTime;
}

void ABaseNearEnemy::FoolMove(float DeltaTime)
{
	if (checkPlayerFollow()) return;
	
	if (StateChangeTimer > FoolWait)
	{
		SetIdle();
		return;
	}
	StateChangeTimer += DeltaTime;
	InputDirection = FoolTargetRot.Vector();
	setRotateToTarget(DeltaTime);
}

void ABaseNearEnemy::IdleMove(float DeltaTime){
	
	float Rand = FMath::FRandRange(0.f, 1.f);
	
	if (checkPlayerFollow()) return;
	
	if (Rand < 0.3f)
	{
		EnterWatchingMove();
	}
	else if (Rand < 0.6f)
	{
		state = EEnemyState::TeaBagging;
	}
	else
	{
		EnterFoolMove();
	}
}

//만들고 나서 왜 이렇게 만들면 안되는지 깨달음.
void ABaseNearEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// 사망 상태: 디졸브만 진행, FSM/이동 전부 차단
	if (state == EEnemyState::Dead)
	{
		if (bDissolving)
		{
			DissolveElapsed += DeltaTime;
			const float Alpha = DissolveElapsed / DissolveDuration;

			for (UMaterialInstanceDynamic* Mat : DissolveMats)
			{
				if (Mat) Mat->SetScalarParameterValue(TEXT("DissolveAmount"), Alpha);
			}

			if (Alpha >= 1.f)
			{
				Destroy();
			}
		}
		return;   // 아래 FSM/ResultMoveOffset 도달 차단
	}
	
	switch (state)
	{
		case EEnemyState::Null : 
			break;
		
		case EEnemyState::Idle:
			IdleMove(DeltaTime);
			break;
		
		case EEnemyState::TeaBagging :
			TeaBaggingMove(DeltaTime);
			break;
		
		case EEnemyState::FoolMove :
			FoolMove(DeltaTime);
			break;
		
		case EEnemyState::Follow: 
			FollowMove(DeltaTime);
			break;
		
		case EEnemyState::Attack:
			AttackMove(DeltaTime);
			break;
		
		case EEnemyState::Hitted:
			HittedMove(DeltaTime);
			break;
		
		case EEnemyState::Watching :
			WatchingMove(DeltaTime);
			break;
		case EEnemyState::Spawning :
			SpawnElapsed += DeltaTime;
			const float Alpha = 1.f - FMath::Clamp(SpawnElapsed / SpawnDuration, 0.f, 1.f);
			for (UMaterialInstanceDynamic* Mat : DissolveMats)
			{
				if (Mat) Mat->SetScalarParameterValue(TEXT("DissolveAmount"), Alpha);
			}

			if (SpawnElapsed >= SpawnDuration)
			{
				GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);  // 복구
				SetIdle();   // AI 가동
			}
			return;
	}
	ResultMoveOffset(DeltaTime);
}

void ABaseNearEnemy::ShowPrompt(bool bExecution)
{
	if (PromptRef) PromptRef->SetPromptMode(bExecution);
	if (PromptWidget) PromptWidget->SetVisibility(true);
}

void ABaseNearEnemy::HidePrompt()
{
	if (PromptWidget) PromptWidget->SetVisibility(false);
}