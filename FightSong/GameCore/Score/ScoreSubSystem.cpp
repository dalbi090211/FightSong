#include "ScoreSubSystem.h"
#include "Kismet/GameplayStatics.h"

int32 UScoreSubsystem::SaveScore(int32 Score, const FString& Name)
{
	if (!CachedSave)
	{
		CachedSave = Cast<UScoreSaveGame>(
			UGameplayStatics::LoadGameFromSlot(TEXT("Ranking"), 0));
		if (!CachedSave)
			CachedSave = Cast<UScoreSaveGame>(
				UGameplayStatics::CreateSaveGameObject(UScoreSaveGame::StaticClass()));
	}

	FScoreEntry NewEntry;
	NewEntry.Name = Name;
	NewEntry.Score = Score;

	int32 InsertIdx = 0;
	while (InsertIdx < CachedSave->Entries.Num()
		&& CachedSave->Entries[InsertIdx].Score >= Score)
	{
		InsertIdx++;
	}

	CachedSave->Entries.Insert(NewEntry, InsertIdx);
	UGameplayStatics::SaveGameToSlot(CachedSave, TEXT("Ranking"), 0);

	return InsertIdx;   // ← 헤더가 FScoreEntry 리턴이니까 NewEntry 반환
}

TArray<FScoreEntry> UScoreSubsystem::GetAround(int32 MyIdx, int32 Range)
{
	TArray<FScoreEntry> Result;
	if (!CachedSave) return Result;

	int32 Start = FMath::Max(0, MyIdx - Range);
	int32 End   = FMath::Min(CachedSave->Entries.Num() - 1, MyIdx + Range);

	for (int32 i = Start; i <= End; i++)
	{
		FScoreEntry Entry = CachedSave->Entries[i];
		Entry.Rank   = i + 1;
		Entry.bIsMe  = (i == MyIdx);
		Result.Add(Entry);
	}
	return Result;
}