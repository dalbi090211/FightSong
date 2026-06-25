#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UtilLibrary.generated.h"

UCLASS()
class FIGHTSONG_API UUtilLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
private :
	static constexpr float MINTIME = 0.1f;
	
public:
	UFUNCTION(BlueprintCallable, Category="Animation")
	static TArray<float> GetPlayRateArray(
		UAnimMontage* Montage,      // 몽타주
		FName NotifyName,           // "Attack" 노티파이 이름
		float TimeToNextBeat,       // 첫 박자까지 남은 시간
		float BeatInterval);        // 한 박자 길이
};