// Fill out your copyright notice in the Description page of Project Settings.


#include "MinigameWidget.h"
#include "Styling/SlateTypes.h"
#include "Styling/SlateBrush.h"
#include "Components/GridPanel.h"
#include "Components/UniformGridPanel.h"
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

	//Initialize Piece Button Map
	TArray<UWidget*> pieceButtons = PieceButtonGridPanel->GetAllChildren();
	for (int i = 0; i < pieceButtons.Num(); i++)
	{
		UMiniGamePieceButtonWidget* button = Cast<UMiniGamePieceButtonWidget>(pieceButtons[i]);
		PieceButtons.Add(button->ActivePiece, button);
		button->SetParentMiniGame(this);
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
		if (ActivePieceButton != nullptr)
		{
			ActivePieceButton->SetColorAndOpacity(ActivePieceButton->BaseColor);
		}

		if (pieceButton->PieceCount > 0)
		{
			ActivePieceButton = pieceButton;
			pieceButton->SetColorAndOpacity(pieceButton->PressedColor);
		}

		/*for (int i = 0; i < HoveredGridButtons.Num(); i++)
		{
			HoveredGridButtons[i]->Button->SetStyle(HoveredGridButtons[i]->DefaultStyle);
		}*/
		
	}
	else if (ActivePieceButton != nullptr)
	{
		UMiniGameGridButtonWidget* gridButton = Cast<UMiniGameGridButtonWidget>(pressedButton);
		if (gridButton != nullptr)
		{
			for (int i = 0; i < HoveredGridButtons.Num(); i++)
			{
				HoveredGridButtons[i]->SetVisibility(ESlateVisibility::Hidden);
			}
			HoveredGridButtons.Empty();
			ActivePieceButton->PieceCount--;
			ActivePieceButton->SetColorAndOpacity(ActivePieceButton->BaseColor);
			ActivePieceButton = nullptr;
		}
	}
}

void UMinigameWidget::OnButtonHovered(UButtonUserWidget* hoveredButton)
{
	if (ActivePieceButton != nullptr)
	{
		UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(hoveredButton);
		if (button != nullptr)
		{
			FindHoveredGridButtons(GridPanel->GetChildIndex(hoveredButton));
		}
	}
}

void UMinigameWidget::FindHoveredGridButtons(int GridButtonIndex)
{
	if (ActivePieceButton != nullptr)
	{
		//Reset old hovered buttons
		for (int i = 0; i < HoveredGridButtons.Num(); i++)
		{
			HoveredGridButtons[i]->Button->SetStyle(HoveredGridButtons[i]->DefaultStyle);
		}
		HoveredGridButtons.Empty();

		//Find indices of buttons in shape
		TArray<int> indices;
		indices.Add(GridButtonIndex);

		switch (ActivePieceButton->ActivePiece)
		{
		case EGamePieceType::Square:
			indices.Add(GridButtonIndex - GameConstants::NumMiniGameColumns);
			indices.Add(GridButtonIndex - GameConstants::NumMiniGameColumns + 1);
			indices.Add(GridButtonIndex + 1);
			break;
		case EGamePieceType::BigCorner:
			indices.Add(GridButtonIndex - 1);
			indices.Add(GridButtonIndex - 2);
			indices.Add(GridButtonIndex + GameConstants::NumMiniGameColumns);
			indices.Add(GridButtonIndex + GameConstants::NumMiniGameColumns * 2);
			break;
		case EGamePieceType::SmallCorner:
			indices.Add(GridButtonIndex + 1);
			indices.Add(GridButtonIndex + GameConstants::NumMiniGameColumns);
			break;
		case EGamePieceType::Line:
			indices.Add(GridButtonIndex - GameConstants::NumMiniGameColumns);
			indices.Add(GridButtonIndex + GameConstants::NumMiniGameColumns);
			break;
		case EGamePieceType::L:
			indices.Add(GridButtonIndex - GameConstants::NumMiniGameColumns);
			indices.Add(GridButtonIndex + GameConstants::NumMiniGameColumns);
			indices.Add(GridButtonIndex + GameConstants::NumMiniGameColumns + 1);
			break;
		case EGamePieceType::T:
			indices.Add(GridButtonIndex - GameConstants::NumMiniGameColumns);
			indices.Add(GridButtonIndex + GameConstants::NumMiniGameColumns);
			indices.Add(GridButtonIndex + 1);
			break;
		}

		//Make sure all indices are on the grid
		indices.Sort();
		
		while (indices[0] < 0)
		{
			for (int i = 0; i < indices.Num(); i++)
			{
				indices[i] += GameConstants::NumMiniGameColumns;
			}
		}

		while (indices[indices.Num() - 1] > GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows - 1)
		{
			for (int i = 0; i < indices.Num(); i++)
			{
				indices[i] -= GameConstants::NumMiniGameColumns;
			}
		}

		//Get button at each index and set style to hovered
		for (int i = 0; i < indices.Num(); i++)
		{
			UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(GridPanel->GetChildAt(indices[i]));
			HoveredGridButtons.Add(button);
			FButtonStyle style = button->Button->GetStyle();
			style.Normal = style.Hovered;
			button->Button->SetStyle(style);
		}
	}
}
