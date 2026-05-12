// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameModeBase.h"

#include "FightSong/Public/PlayerPawn.h"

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
