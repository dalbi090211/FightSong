// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODBlueprintStatics.h"
#include "MusicLibrary.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "fmod_studio.hpp"
#include "fmod.hpp"

#include "MusicSubSystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBeatDelegate);

UCLASS()
class FIGHTSONG_API UMusicSubSystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()
	
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
    
	UFUNCTION(BlueprintCallable, Category="Music")
	void PlayBGM(UFMODEvent* Event);
	
	UFUNCTION(BlueprintCallable, Category="Music")
	void PlayTitleBGM();
    
	UFUNCTION(BlueprintCallable, Category="Music")
	void StopBGM();
    
	UFUNCTION(BlueprintCallable, Category="Music")
	float GetTimeToNextBeat() const;
	
	UFUNCTION(BlueprintCallable)
	UMusicLibrary* GetCommonLibrary() const { return CommonLibrary; }
    
	UFUNCTION(BlueprintCallable, Category="Music")
	void PlaySFX(UFMODEvent* Event);
	
	UFUNCTION(BlueprintCallable, Category="Music")
	void PlaySFXAtLocation(UFMODEvent* Event, FVector Location);
	
	UFUNCTION(BlueprintCallable, Category="Music")
	void PlayParameterSFXAtLocation(UFMODEvent* Event, FVector Location, FName ParamName, float ParamValue);
	
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(UMusicSubSystem, STATGROUP_Tickables); }
	virtual bool IsTickable() const override { return !IsTemplate(); }
	
	UPROPERTY(BlueprintAssignable)
	FOnBeatDelegate OnBeatDelegate;
	
	UPROPERTY(BlueprintReadOnly, Category="Music")
	float BeatInterval = 999.f;
	
	UFUNCTION(BlueprintCallable, Category="Music")
	float GetBGMRemainingSeconds() const;
	
	UPROPERTY(BlueprintReadWrite)
	int CurrentMusicIdx = 0;
	
private:
	UPROPERTY()
	FFMODEventInstance CurrentInstance;
	
	UPROPERTY()
	TObjectPtr<UMusicLibrary> CommonLibrary;
	
	float BeatTimer = 0.f;
	bool bIsPlaying = false;
	bool bBeatOccurred = false;
	
	FMOD::Studio::EventInstance* BGMInstance = nullptr;
	
	static FMOD_RESULT F_CALL BeatCallback(
		FMOD_STUDIO_EVENT_CALLBACK_TYPE type,
		FMOD_STUDIO_EVENTINSTANCE* event,
		void* parameters);
};
