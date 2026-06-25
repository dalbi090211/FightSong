#include "AnimNotify_EndEvade.h"

void UAnimNotify_EndEvade::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	APlayerCharacter* Player = Cast<APlayerCharacter>(MeshComp->GetOwner());
	if (!Player) return;
	Player->bIsEvade = false;
	Player->MoveSpeed = Player->OriginMoveSpeed;
}