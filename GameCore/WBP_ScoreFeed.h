#pragma once

#include "CoreMinimal.h"
#include "ScoreFeed.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"
#include "WBP_ScoreFeed.generated.h"


UCLASS()
class FIGHTSONG_API UWBP_ScoreFeed : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void GenerateFeed(const FString& Text);
	
protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float DeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* Canvas_Feed;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UScoreFeed> ScoreEntryClass;

	UPROPERTY(EditDefaultsOnly)
	int32 MaxEntries = 4;

	UPROPERTY(EditDefaultsOnly)
	float EntryHeight = 40.f;

	UPROPERTY(EditDefaultsOnly)
	float AnimDuration = 0.2f;

private:
	TArray<UScoreFeed*> EntryList;
	TArray<FVector2D> CurrentPos;
	TArray<FVector2D> TargetPos;

	float xSpaceVal = 0.5f;
	float EntrySpacing = 90.f;
	float AnimElapsed = 0.f;
	bool bIsAnimating = false;
};