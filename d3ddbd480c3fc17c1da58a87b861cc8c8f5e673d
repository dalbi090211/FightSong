#include "NormalNearEnemy.h"

void ANormalNearEnemy::PlayAttackMontage()
{
	MoveSpeed = normalMoveSpeed;
}

void ANormalNearEnemy::AttackMove(float DeltaTime)
{
	if (bIsAttacking) return; // 몽타주 재생 중

	float Distance = FVector::Distance(PC->GetPawn()->GetActorLocation(), GetActorLocation());
	if (Distance > AttackRadius)
	{
		InputDirection = PC->GetPawn()->GetActorLocation() - GetActorLocation();
		setRotateToTarget(DeltaTime);
	}
	else
	{
		InputDirection = FVector::ZeroVector;
		bIsAttacking = true;
		AnimInst->Montage_Play(AttackMontage);
		state = EEnemyState::Null;
	}
}