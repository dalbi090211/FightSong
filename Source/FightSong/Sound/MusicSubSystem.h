// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODBlueprintStatics.h"
#include "MusicLibrary.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MusicSubSystem.generated.h"

UCLASS()
class FIGHTSONG_API UMusicSubSystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
    
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
    
	UFUNCTION(BlueprintCallable, Category="Music")
	void PlayBGM(UFMODEvent* Event, float BPM);
	
	UFUNCTION(BlueprintCallable, Category="Music")
	void PlayTitleBGM();
    
	UFUNCTION(BlueprintCallable, Category="Music")
	void StopBGM();
    
	UFUNCTION(BlueprintCallable, Category="Music")
	float GetTimelinePositionSeconds() const;
    
	UFUNCTION(BlueprintCallable, Category="Music")
	float GetTimeToNextBeat() const;
	
	UFUNCTION(BlueprintCallable)
	UMusicLibrary* GetCommonLibrary() const { return CommonLibrary; }
    
private:
	UPROPERTY()
	FFMODEventInstance CurrentInstance;
	
	UPROPERTY()
	TObjectPtr<UMusicLibrary> CommonLibrary;
    
	float CurrentBPM = 86.f;
	bool bIsPlaying = false;
};
