#pragma once

#include "FightSong/Pawn/EnemyCore/BaseNearEnemy.h"
#include "SprintNearEnemy.generated.h"

UCLASS()
class FIGHTSONG_API ASprintNearEnemy : public ABaseNearEnemy
{
	GENERATED_BODY()
private :
	float sprintMoveSpeed = 460.f;
	float sprintWait = 10.f;
	
public:
	
	
protected:
	virtual void PlayAttackMontage() override;
	virtual void AttackMove(float DeltaTime) override;
};