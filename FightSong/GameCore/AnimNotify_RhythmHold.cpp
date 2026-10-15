#include "AnimNotify_RhythmHold.h"
#include "UFightSongAnimInstance.h"

void UAnimNotify_RhythmHold::Notify(USkeletalMeshComponent* MeshComp,
									UAnimSequenceBase* Animation,
									const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (UFightSongAnimInstance* AnimInst =
		Cast<UFightSongAnimInstance>(MeshComp->GetAnimInstance()))
	{
		AnimInst->StartRhythmHold(HoldBeats);
	}
}