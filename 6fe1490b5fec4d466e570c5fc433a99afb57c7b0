// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameModeBase.h"

#include "MusicSubSystem.h"
#include "FightSong/Public/PlayerPawn.h"

class UMusicSubSystem;

AMyGameModeBase::AMyGameModeBase()
{
	static ConstructorHelpers::FClassFinder<APlayerPawn>PawnBPClass(
		TEXT("/Game/Prefabs/BP_Player.BP_Player_C")	
	);
	
	if (PawnBPClass.Succeeded())
	{
		DefaultPawnClass = PawnBPClass.Class;
	}
}

void AMyGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	//debug
	UMusicSubSystem* MusicSys = GetGameInstance()->GetSubsystem<UMusicSubSystem>();
	StartLevel(EGameType::Rogue, MusicSys->GetCommonLibrary()->MusicList[0]);
}

void AMyGameModeBase::StartLevel(EGameType type, FMusicEntry music)
{
	UMusicSubSystem* MusicSys = GetGameInstance()->GetSubsystem<UMusicSubSystem>();
	
	MusicSys->PlayBGM(music.Event, music.BPM);
	
	//추후 개발용
	// switch (type)
	// {
	// 	case EGameType::Rogue:
	// 		StartRogue();
	// 		break;
	// 	case EGameType::Infinity:
	// 		StartInfinity();
	// 		break;	
	// }
}