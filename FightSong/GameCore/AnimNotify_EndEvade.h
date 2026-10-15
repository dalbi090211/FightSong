#pragma once
#include "FightSong/Pawn/PlayerCore/PlayerCharacter.h"

#include "AnimNotify_EndEvade.generated.h"

UCLASS()
class UAnimNotify_EndEvade : public UAnimNotify
{
	GENERATED_BODY()
public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};