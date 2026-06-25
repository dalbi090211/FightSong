#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "WBP_HPBar.generated.h"


class UProgressBar;
class UWidgetComponent;

UCLASS()
class FIGHTSONG_API UWBP_HPBar : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta=(BindWidget)) 
	UProgressBar* HPBar;
};