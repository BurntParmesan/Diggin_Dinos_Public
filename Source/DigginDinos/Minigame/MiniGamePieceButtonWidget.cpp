// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-7-2025: Initial creation - QS


#include "MiniGamePieceButtonWidget.h"
#include "GameConstants.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"


void UMiniGamePieceButtonWidget::SetPieceData(EGamePieceType type, int count)
{
    ActivePiece = type;
    SetPieceCount(count);
    
    Button->WidgetStyle.Normal.SetResourceObject(ButtonIcon);

    switch (type)
    {
    case EGamePieceType::Square:
        Button->WidgetStyle.Normal.ImageSize = FVector2D(140,140);
        break;
    case EGamePieceType::BigCorner:
        Button->WidgetStyle.Normal.ImageSize = FVector2D(210, 210);
        break;
    case EGamePieceType::SmallCorner:
        Button->WidgetStyle.Normal.ImageSize = FVector2D(140, 140);
        break;
    case EGamePieceType::Line:
        Button->WidgetStyle.Normal.ImageSize = FVector2D(70, 210);
        break;
    case EGamePieceType::L:
        Button->WidgetStyle.Normal.ImageSize = FVector2D(140, 210);
        break;
    case EGamePieceType::T:
        Button->WidgetStyle.Normal.ImageSize = FVector2D(140, 210);
        break;
    }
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
