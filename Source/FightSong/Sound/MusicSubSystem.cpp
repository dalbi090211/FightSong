#include "MusicSubSystem.h"

void UMusicSubSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	CommonLibrary = LoadObject<UMusicLibrary>(nullptr, TEXT("/Game/MyContents/DataAssets/MusicLibrary.MusicLibrary"));
}

void UMusicSubSystem::Deinitialize()
{
	StopBGM();
	Super::Deinitialize();
}

void UMusicSubSystem::PlayBGM(UFMODEvent* Event)
{
	CurrentInstance = UFMODBlueprintStatics::PlayEvent2D(GetWorld(), Event, true);
	bIsPlaying = true;

	// FFMODEventInstance에서 raw Instance 꺼내기
	FMOD::Studio::EventInstance* RawInstance = CurrentInstance.Instance;
    
	if (RawInstance)
	{
		RawInstance->setUserData((void*)this);
		RawInstance->setCallback(BeatCallback,
			FMOD_STUDIO_EVENT_CALLBACK_TIMELINE_BEAT);
	}
}

void UMusicSubSystem::StopBGM()
{
	if (CurrentInstance.Instance)
	{
		CurrentInstance.Instance->stop(FMOD_STUDIO_STOP_ALLOWFADEOUT);
		CurrentInstance.Instance->release();
	}
	bIsPlaying = false;
}

//output : 다음 비트까지의 초 단위 시간
float UMusicSubSystem::GetTimeToNextBeat() const
{
	if (!bIsPlaying || BeatInterval <= 0.f) return 0.f;
    
	return BeatInterval - BeatTimer;
}

void UMusicSubSystem::PlaySFX(UFMODEvent* Event)
{
	if (!Event) return;
    
	APlayerController* PC = GetGameInstance()->GetFirstLocalPlayerController();
	if (!PC || !PC->GetPawn()) return;
    
	FVector Location = PC->GetPawn()->GetActorLocation();
	UFMODBlueprintStatics::PlayEventAtLocation(
		GetGameInstance()->GetWorld(), Event, FTransform(Location), true);
}

void UMusicSubSystem::PlaySFXAtLocation(UFMODEvent* Event, FVector Location)
{
	if (!Event) return;
	UFMODBlueprintStatics::PlayEventAtLocation(GetWorld(), Event, FTransform(Location), true);
}

void UMusicSubSystem::PlayParameterSFXAtLocation(UFMODEvent* Event, FVector Location, FName ParamName, float ParamValue)
{
	if (!Event) return;

	FFMODEventInstance Instance = UFMODBlueprintStatics::PlayEventAtLocation(
		GetWorld(), Event, FTransform(Location), false);

	//파라미터 세팅
	UFMODBlueprintStatics::EventInstanceSetParameter(Instance, ParamName, ParamValue);
	
	//세팅 후 시작
	UFMODBlueprintStatics::EventInstancePlay(Instance);
}

float UMusicSubSystem::GetBGMRemainingSeconds() const
{
	if (!CurrentInstance.Instance) return 0.f;

	int Position = 0;
	CurrentInstance.Instance->getTimelinePosition(&Position);

	FMOD::Studio::EventDescription* Desc = nullptr;
	CurrentInstance.Instance->getDescription(&Desc);
	if (!Desc) return 0.f;

	int Length = 0;
	Desc->getLength(&Length);

	return FMath::Max(0, Length - Position) / 1000.f;
}

void UMusicSubSystem::Tick(float DeltaTime)
{
	BeatTimer += DeltaTime;
    
	if (bBeatOccurred)
	{
		bBeatOccurred = false;
		OnBeatDelegate.Broadcast();
		// PlaySFX(CommonLibrary->Metronome.Event);	//족같은 메트로놈 소리를 활성화 시키는 마법의 코드
	}
}

FMOD_RESULT UMusicSubSystem::BeatCallback(FMOD_STUDIO_EVENT_CALLBACK_TYPE type, FMOD_STUDIO_EVENTINSTANCE* event,
                                          void* parameters)
{
	if (type == FMOD_STUDIO_EVENT_CALLBACK_TIMELINE_BEAT)
	{
		FMOD_STUDIO_TIMELINE_BEAT_PROPERTIES* beat =
			(FMOD_STUDIO_TIMELINE_BEAT_PROPERTIES*)parameters;
        
		// BeatManager 인스턴스 가져오기
		void* userData;
		((FMOD::Studio::EventInstance*)event)->getUserData(&userData);
		UMusicSubSystem* Manager = (UMusicSubSystem*)userData;
        
		// BPM 업데이트
		Manager->BeatInterval = 60.f / beat->tempo;
		Manager->BeatTimer = 0.f; // 박자 리셋
		Manager->bBeatOccurred = true;
	}
	return FMOD_OK;
}


void UMusicSubSystem::PlayTitleBGM()
{
	if (!CommonLibrary)
	{
		UE_LOG(LogTemp, Error, TEXT("CommonLibrary null"));
		return;
	}
	PlayBGM(CommonLibrary->TitleBGM.Event);
}
