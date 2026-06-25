#include "FightSong/GameCore/AnimNotify_AttackHit.h"

#include "FightSong/Pawn/BaseCharacter.h"

void UAnimNotify_AttackHit::Notify(USkeletalMeshComponent* MeshComp,
                                   UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (ABaseCharacter* Char = Cast<ABaseCharacter>(MeshComp->GetOwner()))
	{
		Char->OnAttackHit(HitSFX, ShakeScale, HitVFX, Damage);
	}
}

FString UAnimNotify_AttackHit::GetNotifyName_Implementation() const
{
	// 타임라인에서 한눈에 구분되게
	return HitSFX ? FString::Printf(TEXT("Hit %s x%.1f"), *HitSFX->GetName(), ShakeScale)
				  : FString::Printf(TEXT("Hit x%.1f"), ShakeScale);
}