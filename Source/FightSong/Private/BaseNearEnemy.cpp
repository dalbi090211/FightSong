// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseNearEnemy.h"
#include "NearEnemyAIController.h"

ABaseNearEnemy::ABaseNearEnemy()
{
	AIControllerClass = ANearEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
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

