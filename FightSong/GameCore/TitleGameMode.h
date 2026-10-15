#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TitleGameMode.generated.h"

UCLASS()
class ATitleGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	ATitleGameMode();

protected:
	virtual void BeginPlay() override;

	// 에디터에서 타이틀 UI 위젯 클래스를 지정할 수 있도록 노출
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> TitleWidgetClass;
};
