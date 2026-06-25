#pragma once

#include "FightSong/GameCore/Attack/AttackLibrary.h"
#include "FightSong/Pawn/EnemyCore/BaseNearEnemy.h"
#include "NormalNearEnemy.generated.h"

UCLASS()
class FIGHTSONG_API ANormalNearEnemy : public ABaseNearEnemy
{
	GENERATED_BODY()
	
private :
	
	float AttackRadius = 80.f;
	float normalMoveSpeed = 420.f;	//등가속 운동이 더 자연스러울 것 같긴 한데 일단 선형으로 해둠
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	UAttackLibrary* NormalAttack;
	
protected:
	virtual void PlayAttackMontage() override;
	virtual void AttackMove(float DeltaTime) override;
	
};
