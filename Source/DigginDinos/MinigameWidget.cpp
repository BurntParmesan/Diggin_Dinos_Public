// Fill out your copyright notice in the Description page of Project Settings.


#include "MinigameWidget.h"
#include "Components/GridPanel.h"
#include "Components/Button.h"
#include "MiniGameGridButtonWidget.h"
#include "MiniGamePieceButtonWidget.h"
#include "GameConstants.h"

void UMinigameWidget::NativeConstruct()
{
	Super::NativeConstruct();

	//Generate Grid
	for (int i = 0; i < GameConstants::NumMiniGameRows; i++)
	{
		for (int j = 0; j < GameConstants::NumMiniGameColumns; j++)
		{
			UMiniGameGridButtonWidget* widget = CreateWidget<UMiniGameGridButtonWidget>(this, GridButtonWidgetTemplate);
			GridPanel->AddChildToGrid(widget, i, j);
			widget->SetParentMiniGame(this);
		}
	}

	//Randomize Pieces
	for (int i = 0; i < GameConstants::NumInitialMiniGamePieces; i++)
	{
		EGamePieceType randPiece = EGamePieceType(FMath::RandRange(1, GameConstants::NumMiniGamePieceTypes));
		PieceButtons[randPiece]->PieceCount++;
	}
}

void UMinigameWidget::OnButtonPressed(UButtonUserWidget* pressedButton)
{
	UMiniGamePieceButtonWidget* pieceButton = Cast<UMiniGamePieceButtonWidget>(pressedButton);
	if (pieceButton != nullptr)
	{
		ActivePieceButton = pieceButton;
	}
	else if (ActivePieceButton != nullptr)
	{
		UMiniGameGridButtonWidget* gridButton = Cast<UMiniGameGridButtonWidget>(pressedButton);
		if (gridButton != nullptr)
		{

		}
	}
}
