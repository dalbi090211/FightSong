#pragma once

#include "FightSong/Pawn/EnemyCore/BaseNearEnemy.h"
#include "NormalNearEnemy.generated.h"

UCLASS()
class FIGHTSONG_API ANormalNearEnemy : public ABaseNearEnemy
{
	GENERATED_BODY()
	
private :
	float AttackRadius = 40.f;
	float normalMoveSpeed = 260.f;
	
public:
	
	
protected:
	virtual void PlayAttackMontage() override;
	virtual void AttackMove(float DeltaTime) override;
};
