// WBP_ScoreFeed.cpp

#include "WBP_ScoreFeed.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanelSlot.h"

void UWBP_ScoreFeed::NativeConstruct()
{
	Super::NativeConstruct();
}

void UWBP_ScoreFeed::GenerateFeed(const FString& Text)
{
	if (!ScoreEntryClass) return;

	UUserWidget* NewEntry = CreateWidget<UUserWidget>(GetOwningPlayer(), ScoreEntryClass);
	if (!NewEntry) return;

	UScoreFeed* ScoreEntry = Cast<UScoreFeed>(NewEntry);
	if (!ScoreEntry) return;
	ScoreEntry->SetEntryText(Text);

	UCanvasPanelSlot* PanelSlot = Canvas_Feed->AddChildToCanvas(ScoreEntry);
	PanelSlot->SetSize(FVector2D(300.f, EntryHeight));

	// 새 항목 시작 위치 = 목표 위치와 동일한 방향 오프셋에서 시작
	FVector2D ResultPos = FVector2D(0.f, 0.f);
	FVector2D StartPos = ResultPos + FVector2D(-EntrySpacing * xSpaceVal, EntrySpacing);
	PanelSlot->SetPosition(StartPos);

	EntryList.Insert(ScoreEntry, 0);
	CurrentPos.Insert(StartPos, 0);
	TargetPos.Insert(ResultPos, 0);

	// 기존 항목들 목표를 우상단으로 밀어냄
	for (int i = 1; i < EntryList.Num(); i++)
		TargetPos[i] = FVector2D(i * EntrySpacing * xSpaceVal, -(i * EntrySpacing));

	for (int i = 1; i < CurrentPos.Num(); i++)
		CurrentPos[i] = FVector2D((i-1) * EntrySpacing * xSpaceVal, -((i-1) * EntrySpacing));
	
	if (EntryList.Num() > MaxEntries)
	{
		Canvas_Feed->RemoveChild(EntryList.Last());
		EntryList.Pop();
		CurrentPos.Pop();
		TargetPos.Pop();
	}

	AnimElapsed = 0.f;
	bIsAnimating = true;
}

void UWBP_ScoreFeed::NativeTick(const FGeometry& MyGeometry, float DeltaTime)
{
	Super::NativeTick(MyGeometry, DeltaTime);

	if (!bIsAnimating) return;

	AnimElapsed += DeltaTime;
	float Alpha = FMath::Clamp(AnimElapsed / AnimDuration, 0.f, 1.f);
	float EasedAlpha = 1.f - FMath::Square(1.f - Alpha);

	for (int i = 0; i < EntryList.Num(); i++)
	{
		FVector2D NewPos = FMath::Lerp(CurrentPos[i], TargetPos[i], EasedAlpha);

		UCanvasPanelSlot* PanelSlot = Cast<UCanvasPanelSlot>(EntryList[i]->Slot);
		if (PanelSlot) PanelSlot->SetPosition(NewPos);
	}

	if (Alpha >= 1.f)
	{
		CurrentPos = TargetPos;
		bIsAnimating = false;
	}
}