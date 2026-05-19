// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MusicLibrary.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"

UENUM(BlueprintType)
enum class EGameType : uint8
{
	Rogue      UMETA(DisplayName = "Rogue"),
	Infinity      UMETA(DisplayName = "Infinity"),
};

UCLASS()
class FIGHTSONG_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
private : 
	
public :
	AMyGameModeBase();
	
	UFUNCTION(BlueprintImplementableEvent, Category="GameFlow")
	void StartRogue();
	UFUNCTION(BlueprintImplementableEvent, Category="GameFlow")
	void StartInfinity();
	UFUNCTION(BlueprintImplementableEvent, Category="GameFlow")
	void OnPlayerDied();
	UFUNCTION(BlueprintImplementableEvent, Category="GameFlow")
	void OnPlayerHealthChanged();
	UFUNCTION(BlueprintCallable, Category = "GameFlow")
	void StartLevel(EGameType type, FMusicEntry music);
	
protected:
	virtual void BeginPlay() override;
	
};
