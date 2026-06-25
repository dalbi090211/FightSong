#include "NormalNearEnemy.h"

void ANormalNearEnemy::PlayAttackMontage()
{
	MoveSpeed = normalMoveSpeed;
}

void ANormalNearEnemy::AttackMove(float DeltaTime)
{
	float Distance = FVector::Distance(PC->GetPawn()->GetActorLocation(), GetActorLocation());
	
	if (Distance > AttackRadius)
	{
		InputDirection = PC->GetPawn()->GetActorLocation() - GetActorLocation();
		setRotateToTarget(DeltaTime);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Normal Attack Start"));
		InputDirection = FVector::ZeroVector;
		CurAttack = NormalAttack;
		bIsAttacking = true;
		StartAttackMontage(NormalAttack->Montage);
		state = EEnemyState::Null;
	}
}