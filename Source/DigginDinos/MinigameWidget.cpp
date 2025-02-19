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

void UMinigameWidget::FindHoveredGridButtons(int anchorIndex)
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
		indices.Add(anchorIndex);

		switch (ActivePieceButton->ActivePiece)
		{
		case EGamePieceType::Square:
			indices.Add(anchorIndex - GameConstants::NumMiniGameColumns);
			indices.Add(anchorIndex - GameConstants::NumMiniGameColumns + 1);
			indices.Add(anchorIndex + 1);
			break;
		case EGamePieceType::BigCorner:
			indices.Add(anchorIndex - 1);
			indices.Add(anchorIndex - 2);
			indices.Add(anchorIndex + GameConstants::NumMiniGameColumns);
			indices.Add(anchorIndex + GameConstants::NumMiniGameColumns * 2);
			break;
		case EGamePieceType::SmallCorner:
			indices.Add(anchorIndex + 1);
			indices.Add(anchorIndex + GameConstants::NumMiniGameColumns);
			break;
		case EGamePieceType::Line:
			indices.Add(anchorIndex - GameConstants::NumMiniGameColumns);
			indices.Add(anchorIndex + GameConstants::NumMiniGameColumns);
			break;
		case EGamePieceType::L:
			indices.Add(anchorIndex - GameConstants::NumMiniGameColumns);
			indices.Add(anchorIndex - GameConstants::NumMiniGameColumns * 2);
			indices.Add(anchorIndex + 1);
			break;
		case EGamePieceType::T:
			indices.Add(anchorIndex - GameConstants::NumMiniGameColumns);
			indices.Add(anchorIndex + GameConstants::NumMiniGameColumns);
			indices.Add(anchorIndex + 1);
			break;
		}

		CheckIndiciesAreOnGrid(indices, anchorIndex);
		//RotateGridShape(indices, anchorIndex);
		//CheckIndiciesAreOnGrid(indices, anchorIndex);
		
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

void UMinigameWidget::CheckIndiciesAreOnGrid(TArray<int>& indices, int& anchor)
{
	indices.Sort();

	int anchorListPos;
	for (int i = 0; i < indices.Num() - 1; i++)
	{
		if (indices[i] == anchor)
		{
			anchorListPos = i;
			break;
		}
	}

	//Check if shape loops horizontally
	for (int i = 0; i < indices.Num() - 1; i++)
	{
		//Get x coordinate of a pair of indicies
		int x1 = indices[i] % GameConstants::NumMiniGameColumns;
		int x2 = indices[i + 1] % GameConstants::NumMiniGameColumns;

		//Flip x values if negative
		if (x1 < 0)
			x1 += GameConstants::NumMiniGameColumns - 1;

		if (x2 < 0)
			x2 += GameConstants::NumMiniGameColumns - 1;

		if (abs(x1 - x2) > 1)
		{
			int mouseX = anchor % GameConstants::NumMiniGameColumns;
			if (mouseX > GameConstants::NumMiniGameColumns / 2)
			{
				for (int j = 0; j < indices.Num(); j++)
				{
					indices[j]--;
				}
			}
			else
			{
				for (int j = 0; j < indices.Num(); j++)
				{
					indices[j]++;
				}
			}
			i = -1;
		}
	}

	//Check if indicies are too high or low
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

	anchor = indices[anchorListPos];
}

void UMinigameWidget::RotateGridShape(TArray<int>& indices, int& anchor)
{
	int anchorListPos;
	for (int i = 0; i < indices.Num() - 1; i++)
	{
		if (indices[i] == anchor)
		{
			anchorListPos = i;
			break;
		}
	}
	int anchorX = anchor % GameConstants::NumMiniGameColumns;
	int anchorY = anchor / GameConstants::NumMiniGameColumns;

	for (int i = 0; i < RotationSteps; i++)
	{
		for (int j = 0; j < indices.Num(); j++)
		{
			int x = indices[j] % GameConstants::NumMiniGameColumns;
			if (x < 0)
				x += GameConstants::NumMiniGameColumns - 1;
			x -= anchorX;

			int y = indices[j] / GameConstants::NumMiniGameColumns;
			y -= anchorY;

			int newX = y * -1 + anchorX;
			int newY = x + anchorY;

			indices[j] = newY * GameConstants::NumMiniGameColumns + newX;
			int h = 1;
		}
	}

	anchor = indices[anchorListPos];
}
