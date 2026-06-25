#include "ScoreFeed.h"


void UScoreFeed::SetEntryText(const FString& InText)
{
	if (Txt_Score)
		Txt_Score->SetText(FText::FromString(InText));
}