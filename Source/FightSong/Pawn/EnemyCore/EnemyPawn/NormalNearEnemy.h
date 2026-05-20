#pragma once

#include "FightSong/Pawn/EnemyCore/BaseNearEnemy.h"
#include "NormalNearEnemy.generated.h"

UCLASS()
class FIGHTSONG_API ANormalNearEnemy : public ABaseNearEnemy
{
	GENERATED_BODY()
	
public:
	
	
protected:
	UFUNCTION(BlueprintCallable)
	virtual bool IdleMove();
	
	UFUNCTION(BlueprintCallable)
	virtual bool AttackMove();
	
	UFUNCTION(BlueprintCallable)
	virtual bool HittedMove();
};
