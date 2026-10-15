#pragma once

#include "CoreMinimal.h"
#include "HitReactionTypes.generated.h"

UENUM(BlueprintType)
enum class EHitReactionType : uint8
{
	None        UMETA(DisplayName = "리액션 없음"),
	Light       UMETA(DisplayName = "가벼운 피격"),
	Heavy       UMETA(DisplayName = "강한 피격"),
	KnockDown   UMETA(DisplayName = "넘어짐"),
	Execution   UMETA(DisplayName = "처형"),
};