#include "TitleGameMode.h"
#include "Blueprint/UserWidget.h"
#include "FightSong/Sound/MusicSubSystem.h"
#include "Kismet/GameplayStatics.h"

ATitleGameMode::ATitleGameMode()
{
	// 타이틀에서는 움직이는 플레이어 폰이 필요 없으므로 기본 관전자 폰을 쓰거나 생략합니다.
	DefaultPawnClass = nullptr; 
	PrimaryActorTick.bCanEverTick = false; // 틱 비활성화로 최적화
}

void ATitleGameMode::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PC)
	{
		PC->bShowMouseCursor = true;
        
		FInputModeUIOnly InputMode;
		PC->SetInputMode(InputMode);
	}

	if (TitleWidgetClass)
	{
		UUserWidget* TitleWidget = CreateWidget<UUserWidget>(GetWorld(), TitleWidgetClass);
		if (TitleWidget)
		{
			TitleWidget->AddToViewport();
		}
		
		UMusicSubSystem* MusicSys = GetGameInstance()->GetSubsystem<UMusicSubSystem>();
		MusicSys->PlayBGM(MusicSys->GetCommonLibrary()->TitleBGM.Event);
	}
}