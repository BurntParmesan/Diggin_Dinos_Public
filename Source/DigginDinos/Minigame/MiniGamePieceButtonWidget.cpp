// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-7-2025: Initial creation - QS


#include "MiniGamePieceButtonWidget.h"
#include "GameConstants.h"
#include "Components/TextBlock.h"
#include "MinigamePiece.h"


void UMiniGamePieceButtonWidget::SetPieceData(AMinigamePiece* data)
{
    PieceData = data;
    ActivePiece = PieceData->pieceType;
    SetPieceCount(PieceData->Amount);
}

void UMiniGamePieceButtonWidget::SetPieceCount(int count)
{
    PieceData->Amount = count;
    PieceCountText->SetText(FText::FromString(FString::FromInt(PieceData->Amount)));
}

int UMiniGamePieceButtonWidget::GetPieceCount()
{
    return PieceData->Amount;
}

void UMiniGamePieceButtonWidget::OnHovered()
{
}

void UMiniGamePieceButtonWidget::OnUnhovered()
{
}
