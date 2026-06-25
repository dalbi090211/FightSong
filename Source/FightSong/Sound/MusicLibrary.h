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
    
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UFMODEvent> Event;
    
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString DisplayName;
};

UCLASS()
class FIGHTSONG_API UMusicLibrary : public UDataAsset
{
	GENERATED_BODY()	
    
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Music")
	FMusicEntry TitleBGM;
    
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Music")
	TArray<FMusicEntry> MusicList;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Music")
	FMusicEntry ResultBGM;
    
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Music")
	FMusicEntry Metronome;
};