#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ScoreSaveGame.generated.h"

USTRUCT(BlueprintType)
struct FScoreEntry
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) FString Name;
	UPROPERTY(BlueprintReadOnly) int32 Score = 0;
	UPROPERTY(BlueprintReadOnly) int32 Rank = 0;
	UPROPERTY(BlueprintReadOnly) bool bIsMe = false;
};
UCLASS()
class FIGHTSONG_API UScoreSaveGame : public USaveGame
{
	GENERATED_BODY()
public:
	UPROPERTY()
	TArray<FScoreEntry> Entries;
};