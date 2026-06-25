#pragma once

#include "BeatObject.generated.h"

UCLASS()
class ABeatObject : public AActor
{
	GENERATED_BODY()
public:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnBeat();
};
