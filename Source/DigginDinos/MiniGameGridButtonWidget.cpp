// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - QS


#include "MiniGameGridButtonWidget.h"
#include "MinigameWidget.h"
#include "Components/Button.h"

void UMiniGameGridButtonWidget::NativeConstruct()
{
	Button->OnClicked.AddDynamic(this, &UMiniGameGridButtonWidget::OnClicked);
	Button->OnHovered.AddDynamic(this, &UMiniGameGridButtonWidget::OnHovered);
	Button->OnUnhovered.AddDynamic(this, &UMiniGameGridButtonWidget::OnUnhovered);
	DefaultStyle = Button->GetStyle();
}

void UMiniGameGridButtonWidget::SetParentMiniGame(UMinigameWidget* game)
{
	ParentMiniGame = game;
}

void UMiniGameGridButtonWidget::OnClicked()
{
	ParentMiniGame->OnButtonPressed(this);
}

void UMiniGameGridButtonWidget::OnHovered()
{
	ParentMiniGame->OnButtonHovered(this);
}

void UMiniGameGridButtonWidget::OnUnhovered()
{
	ParentMiniGame->OnButtonUnhovered(this);
}
