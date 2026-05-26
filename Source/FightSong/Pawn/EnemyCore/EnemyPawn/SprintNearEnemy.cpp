#include "SprintNearEnemy.h"

void ASprintNearEnemy::PlayAttackMontage()
{
	StateChangeTimer = 0.f;
	MoveSpeed = sprintMoveSpeed;
}

void ASprintNearEnemy::AttackMove(float DeltaTime)
{
	if (bIsAttacking)
	{
		return;
	}
	else
	{
		setRotateToTarget(DeltaTime);
		StateChangeTimer += DeltaTime;
		if (StateChangeTimer > sprintWait) SetIdle();
	}
}


