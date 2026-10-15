#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "UFightSongAnimInstance.generated.h"

UCLASS()
class FIGHTSONG_API UFightSongAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	void SetPlayRates(const TArray<float>& InRates)
	{
		PlayRates = InRates;
		PlayRateIndex = 0;   // [0]은 Montage_Play에서 이미 적용됨
	}

	void StartRhythmHold(int32 HoldBeats);
	void CancelRhythmHold(UAnimMontage* Montage = nullptr);

protected:
	// 스켈레톤 노티파이 "Rhythm" 발화 시 자동 호출 (이름 규칙: AnimNotify_노티파이이름)
	UFUNCTION()
	void AnimNotify_Rhythm();

	// 비트 델리게이트 콜백 — AddDynamic 바인딩 대상이라 UFUNCTION 필수
	UFUNCTION()
	void OnHoldBeat();

	virtual void NativeUninitializeAnimation() override;
	
	UFUNCTION()
	void AnimNotify_FreezePose();

private:
	TArray<float> PlayRates;
	int32 PlayRateIndex = 0;

	// 홀드 상태
	UPROPERTY()
	TObjectPtr<UAnimMontage> HeldMontage;

	int32 RemainingHoldBeats = 0;
};