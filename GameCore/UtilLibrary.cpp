#include "UtilLibrary.h"

TArray<float> UUtilLibrary::GetPlayRateArray(
	   UAnimMontage* Montage,
	   FName NotifyName,
	   float TimeToNextBeat,
	   float BeatInterval)
{
	TArray<float> Result;
	TArray<float> NotifyTimes;

	for (FAnimNotifyEvent& Notify : Montage->Notifies)
	{
		if (Notify.NotifyName == NotifyName)
			NotifyTimes.Add(Notify.GetTriggerTime());
	}
	NotifyTimes.Sort();

	if (NotifyTimes.Num() == 0)
	{
		UE_LOG(LogTemp, Error, TEXT("GetPlayRateArray: '%s'에서 '%s' 노티파이를 찾지 못함"),
		   *GetNameSafe(Montage), *NotifyName.ToString());
		Result.Add(1.0f);
		return Result;
	}

	// i == 0
	float SegmentLength = NotifyTimes[0];
	float TargetTime = TimeToNextBeat;

	if (MINTIME > TargetTime) TargetTime += BeatInterval;
	Result.Add(SegmentLength / TargetTime);

	for (int i = 1; i < NotifyTimes.Num(); i++)
	{
		SegmentLength = NotifyTimes[i] - NotifyTimes[i-1];
		TargetTime = BeatInterval;
		Result.Add(SegmentLength / TargetTime);
	}
	float MontageLength = Montage->GetPlayLength();
	float LastNotifyTime = NotifyTimes.Last();
	float TailLength = MontageLength - LastNotifyTime;

	// 꼬리 구간에 1비트 할당
	Result.Add(TailLength / BeatInterval);

	return Result;
}