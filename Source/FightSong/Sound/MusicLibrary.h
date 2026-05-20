// MusicLibrary.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MusicLibrary.generated.h"

class UFMODEvent;

USTRUCT(BlueprintType)
struct FMusicEntry
{
	GENERATED_BODY()
    
	UPROPERTY(EditAnywhere)
	TObjectPtr<UFMODEvent> Event;
    
	UPROPERTY(EditAnywhere)
	float BPM = 120.f;
    
	UPROPERTY(EditAnywhere)
	FString DisplayName;
};

UCLASS()
class FIGHTSONG_API UMusicLibrary : public UDataAsset
{
	GENERATED_BODY()
    
public:
	UPROPERTY(EditAnywhere, Category="Music")
	FMusicEntry TitleBGM;
    
	UPROPERTY(EditAnywhere, Category="Music")
	TArray<FMusicEntry> MusicList;
	
	UPROPERTY(EditAnywhere, Category="Music")
	FMusicEntry ResultBGM;
    
};