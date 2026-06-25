#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_RhythmHold.generated.h"

UCLASS(meta = (DisplayName = "Rhythm Hold"))
class FIGHTSONG_API UAnimNotify_RhythmHold : public UAnimNotify
{
	GENERATED_BODY()

public:
	// 몇 박자 멈출지 — 몽타주 에디터에서 노티파이 클릭하면 디테일에 노출됨
	UPROPERTY(EditAnywhere, Category = "Rhythm")
	int32 HoldBeats = 1;

	virtual void Notify(USkeletalMeshComponent* MeshComp,
						UAnimSequenceBase* Animation,
						const FAnimNotifyEventReference& EventReference) override;

	virtual FString GetNotifyName_Implementation() const override
	{
		return FString::Printf(TEXT("Hold %d Beat"), HoldBeats);  // 타임라인에 표시될 이름
	}
};