#include "WBP_KeyPrompt.h"

void UWBP_KeyPrompt::SetPromptMode(bool bExecution)
{
	KeyText->SetText(FText::FromString(bExecution ? TEXT("E") : TEXT("SPACE")));
	KeyBG->SetColorAndOpacity(bExecution ? FLinearColor::Red
										 : FLinearColor(0.2f, 1.f, 0.4f));   // 참고 이미지의 초록/빨강
}