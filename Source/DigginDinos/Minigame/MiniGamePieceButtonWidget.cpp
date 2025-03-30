// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-7-2025: Initial creation - QS


#include "MiniGamePieceButtonWidget.h"
#include "GameConstants.h"
#include "Components/TextBlock.h"
#include "MinigamePiece.h"


void UMiniGamePieceButtonWidget::SetPieceData(EGamePieceType type, int count)
{
    ActivePiece = type;
    SetPieceCount(count);
}

void UMiniGamePieceButtonWidget::SetPieceCount(int count)
{
    Count = count;
    PieceCountText->SetText(FText::FromString(FString::FromInt(Count)));
}

int UMiniGamePieceButtonWidget::GetPieceCount()
{
    return Count;
}

void UMiniGamePieceButtonWidget::OnHovered()
{
}

void UMiniGamePieceButtonWidget::OnUnhovered()
{
}
