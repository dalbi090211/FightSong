#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ScoreSaveGame.h"          // FScoreEntry + UScoreSaveGame 둘 다 여기서 옴
#include "ScoreSubSystem.generated.h"

UCLASS()
class FIGHTSONG_API UScoreSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	int32 SaveScore(int32 Score, const FString& Name);

	UFUNCTION(BlueprintCallable)
	TArray<FScoreEntry> GetAround(int32 MyIdx, int32 Range);

private:
	UPROPERTY()
	UScoreSaveGame* CachedSave = nullptr;
};