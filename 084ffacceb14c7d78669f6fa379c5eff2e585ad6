#include "BaseNearEnemy.h"

#include "FightSong/GameCore/MyGameModeBase.h"

ABaseNearEnemy::ABaseNearEnemy()
{
	
}

void ABaseNearEnemy::BeginPlay()
{
	Super::BeginPlay();
	PC = GetWorld()->GetFirstPlayerController();
	setRotateToTarget();
}

void ABaseNearEnemy::ResultMoveOffset(float DeltaTime)
{
	if (!InputDirection.IsNearlyZero())
	{
		FVector WorldMoveDir = InputDirection.GetSafeNormal();
		WorldMoveDir.Z = 0.f;

		// 에너미 로컬 기준으로 변환
		FVector LocalDir = GetActorRotation().UnrotateVector(WorldMoveDir);
		MoveForward = LocalDir.X;
		MoveRight = LocalDir.Y;

		CurrentVelocity = WorldMoveDir * MoveSpeed;
		AddActorWorldOffset(CurrentVelocity * DeltaTime, false);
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
	UE_LOG(LogTemp, Warning, TEXT("Death"));
	if (AMyGameModeBase* GM = Cast<AMyGameModeBase>(GetWorld()->GetAuthGameMode()))
	{
		UE_LOG(LogTemp, Warning, TEXT("Remove"));
		GM->EnemyArray.Remove(this);
		GM->CheckClear();
	}
	Destroy();
}

void ABaseNearEnemy::HandleHealthChanged(float NewHealth, float MaxHealth)
{
	state = EEnemyState::Hitted;
	Super::HandleHealthChanged(NewHealth, MaxHealth);
}

void ABaseNearEnemy::FollowMove(float DeltaTime)
{
	FVector PlayerLocation = PC->GetPawn()->GetActorLocation();
	FVector MyLocation = GetActorLocation();
	float Distance = FVector::Distance(PlayerLocation, MyLocation);

	// 시야 밖으로 나가면 Idle로 복귀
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
	setRotateToTarget();
	StateChangeTimer = 0.f;
	state = EEnemyState::Attack;
	bIsAttacking = true;
	PlayAttackMontage();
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
	
	if (Rand < 0.6f)
	{
		EnterWatchingMove();
	}
	else if (Rand < 0.7f)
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
	ApplyGravity(DeltaTime);
	if (!CanMove) return;
	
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
	}
	ResultMoveOffset(DeltaTime);
}
