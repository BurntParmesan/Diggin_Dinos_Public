// Fill out your copyright notice in the Description page of Project Settings.


#include "MinigameWidget.h"
#include "Components/GridPanel.h"
#include "Components/VerticalBox.h"
#include "Components/Button.h"
#include "ButtonUserWidget.h"
#include "MiniGamePieceButtonWidget.h"
#include "GameConstants.h"

void UMinigameWidget::NativeConstruct()
{
	Super::NativeConstruct();

	for (int i = 0; i < GameConstants::NumMiniGameRows; i++)
	{
		for (int j = 0; j < GameConstants::NumMiniGameColumns; j++)
		{
			UButtonUserWidget* widget = CreateWidget<UButtonUserWidget>(this, GridButtonWidgetTemplate);
			GridPanel->AddChildToGrid(widget, i, j);
			widget->SetParentMiniGame(this);
		}
	}

	for (int i = 0; i < GameConstants::NumActiveMiniGamePieces; i++)
	{
		UButtonUserWidget* widget = CreateWidget<UMiniGamePieceButtonWidget>(this, PieceButtonWidgetTemplate);
		VerticalBox->AddChildToVerticalBox(widget);
		widget->SetParentMiniGame(this);
	}
}

void UMinigameWidget::OnButtonPressed(UButtonUserWidget* pressedButton)
{
	if (pressedButton->GetParent() == Cast<UPanelWidget>(VerticalBox))
	{

	}
}
