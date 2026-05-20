#include "MusicSubSystem.h"
// #include "fmod_studio.hpp"  // raw FMOD API

void UMusicSubSystem::PlayBGM(UFMODEvent* Event, float BPM)
{
	CurrentBPM = BPM;
	CurrentInstance = UFMODBlueprintStatics::PlayEvent2D(GetWorld(), Event, true);
	bIsPlaying = true;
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

float UMusicSubSystem::GetTimelinePositionSeconds() const
{
	if (!CurrentInstance.Instance) return 0.f;
    
	int PositionMs = 0;
	CurrentInstance.Instance->getTimelinePosition(&PositionMs);
	return PositionMs / 1000.f;
}

float UMusicSubSystem::GetTimeToNextBeat() const
{
	if (!bIsPlaying) return 0.f;
    
	const float BeatPeriod = 60.f / CurrentBPM;          // 1박자 길이 (초)
	const float NowSec = GetTimelinePositionSeconds();
	const float BeatsPassed = NowSec / BeatPeriod;        // 지금까지 몇 박자 지났나
	const float NextBeatNum = FMath::CeilToFloat(BeatsPassed);
	const float NextBeatTime = NextBeatNum * BeatPeriod;
	return NextBeatTime - NowSec;
}

void UMusicSubSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	CommonLibrary = LoadObject<UMusicLibrary>(nullptr, TEXT("/Game/Assets/MusicLibrary.MusicLibrary"));
}

void UMusicSubSystem::Deinitialize()
{
	StopBGM();
	Super::Deinitialize();
}

void UMusicSubSystem::PlayTitleBGM()
{
	if (!CommonLibrary)
	{
		UE_LOG(LogTemp, Error, TEXT("CommonLibrary null"));
		return;
	}
	PlayBGM(CommonLibrary->TitleBGM.Event, CommonLibrary->TitleBGM.BPM);
}