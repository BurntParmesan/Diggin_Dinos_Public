// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-7-2025: Initial creation - QS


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
	if (!bIsArtifact)
	{
		ParentMiniGame->OnButtonPressed(this);
	}
}

void UMiniGameGridButtonWidget::OnHovered()
{
	if (!bIsArtifact)
	{
		ParentMiniGame->OnButtonHovered(this);
	}
}

void UMiniGameGridButtonWidget::OnUnhovered()
{
	if (!bIsArtifact)
	{
		ParentMiniGame->OnButtonUnhovered(this);
	}
}
