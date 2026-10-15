#pragma once
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"
#include "WBP_KeyPrompt.generated.h"

UCLASS()
class FIGHTSONG_API UWBP_KeyPrompt : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> KeyText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> KeyBG;

	UFUNCTION(BlueprintCallable)
	void SetPromptMode(bool bExecution);   // false = Space(회피), true = E(처형)
};
