#include "BeatObject.h"

#include "MusicSubSystem.h"

void ABeatObject::BeginPlay()
{
	Super::BeginPlay();
    
	if (UMusicSubSystem* Music = GetGameInstance()->GetSubsystem<UMusicSubSystem>())
	{
		Music->OnBeatDelegate.AddDynamic(this, &ABeatObject::OnBeat);
	}
}

void ABeatObject::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
    
	if (UMusicSubSystem* Music = GetGameInstance()->GetSubsystem<UMusicSubSystem>())
	{
		Music->OnBeatDelegate.RemoveAll(this);
	}
}