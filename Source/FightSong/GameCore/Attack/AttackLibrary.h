// MusicLibrary.h
#pragma once

#include "CoreMinimal.h"
#include "NiagaraSystem.h"
#include "Engine/DataAsset.h"
#include "FightSong/GameCore/HitReactionTypes.h"
#include "AttackLibrary.generated.h"

class UFMODEvent;

UCLASS(BlueprintType)
class FIGHTSONG_API UAttackLibrary : public UDataAsset
{
	GENERATED_BODY()
    
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> Montage;
	
	// UAttackDataAsset.h에 추가
	UPROPERTY(EditAnywhere, Category = "Attack")
	EHitReactionType HitReactionType = EHitReactionType::Light;

	UPROPERTY(EditAnywhere, Category = "Attack")
	float Damage = 1.f;
};