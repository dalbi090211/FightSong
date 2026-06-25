// AnimNotify_AttackHit.h
#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "FMODEvent.h"
#include "NiagaraSystem.h"
#include "AnimNotify_AttackHit.generated.h"

UCLASS(meta = (DisplayName = "Attack Hit"))
class FIGHTSONG_API UAnimNotify_AttackHit : public UAnimNotify
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="Hit")
	TObjectPtr<UFMODEvent> HitSFX;
	
	UPROPERTY(EditAnywhere, Category="Hit")
	float SFXParameter;

	UPROPERTY(EditAnywhere, Category="Hit")
	float ShakeScale = 1.f;

	UPROPERTY(EditAnywhere, Category="Hit")
	float Damage = 1.f;
	
	// 타격별 VFX도 다르게 하고 싶으면
	UPROPERTY(EditAnywhere, Category="Hit")
	TObjectPtr<UNiagaraSystem> HitVFX;

	virtual void Notify(USkeletalMeshComponent* MeshComp,
						UAnimSequenceBase* Animation,
						const FAnimNotifyEventReference& EventReference) override;

	virtual FString GetNotifyName_Implementation() const override;
};