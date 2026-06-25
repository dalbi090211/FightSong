#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "ScoreFeed.generated.h"


UCLASS()
class FIGHTSONG_API UScoreFeed : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void SetEntryText(const FString& InText);
	
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* Txt_Score;
};