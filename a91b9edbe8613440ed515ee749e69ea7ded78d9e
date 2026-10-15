// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseNearEnemy.h"

ABaseNearEnemy::ABaseNearEnemy()
{
}

void ABaseNearEnemy::BeginPlay()
{
	Super::BeginPlay();
	PC = GetWorld()->GetFirstPlayerController();
}

void ABaseNearEnemy::HandleDeath()
{
	Super::HandleDeath();
	Destroy();
}

void ABaseNearEnemy::HandleHealthChanged(float NewHealth, float MaxHealth)
{
	Super::HandleHealthChanged(NewHealth, MaxHealth);
	UE_LOG(LogTemp, Warning, TEXT("Health Changed %f"), NewHealth);
}

void ABaseNearEnemy::FollowMove(float DeltaTime)
{
}


//animnotify에서 끝날 때 null에서 setidle 호출
void ABaseNearEnemy::TeaBaggingMove()
{
	AnimInst->Montage_Play(TeaBaggingMontage);
	state = EEnemyState::Null;
}

void ABaseNearEnemy::FoolMove()
{
	if (FoolMoveTimer <= 0.f)
	{
		SetIdle();
		return;
	}
	FoolMoveTimer -= GetWorld()->GetDeltaSeconds();
	InputDirection = FoolTargetRot.Vector();
}

void ABaseNearEnemy::IdleMove(float DeltaTime){
	FVector PlayerLocation = PC->GetPawn()->GetActorLocation();
	FVector MyLocation = GetActorLocation();
	float Distance = FVector::Distance(PlayerLocation, MyLocation);
			
	if (ViewMaxRadius < Distance)
	{
		state = EEnemyState::Follow;
		return;
	}
	else
	{
		if (FMath::RandBool())
		{
			state = EEnemyState::TeaBagging;
		}
		else
		{
			float RandomAngle = FMath::FRandRange(0.f, 2.f * PI);
			FoolTargetRot = FRotator(0, FMath::RadiansToDegrees(RandomAngle), 0);
			FoolMoveTimer = FMath::FRandRange(1.f, 3.f);
			AnimInst->Montage_Play(FoolMoveMontage);
			state = EEnemyState::FoolMove;
		}
	}
	UE_LOG(LogTemp, Warning, TEXT("IdleMove Invalid Access"));
}

void ABaseNearEnemy::Tick(float DeltaTime)
{
	if (!CanMove) return;
	
	switch (state)
	{
		case EEnemyState::Null : 
			break;
		case EEnemyState::Idle:
			IdleMove(DeltaTime);
			break;
		
		case EEnemyState::TeaBagging :
			TeaBaggingMove();
			break;
		
		case EEnemyState::FoolMove :
			FoolMove();
			break;
		
		case EEnemyState::Follow: 
			FollowMove(DeltaTime);
			break;
		
		case EEnemyState::Attack:
			AttackMove();
			break;
		
		case EEnemyState::Hitted:
			HittedMove();
			break;
	}
	Super::Tick(DeltaTime);
}
