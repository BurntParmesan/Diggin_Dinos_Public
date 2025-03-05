// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - QS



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
		//Top Grid
		for (int j = 0; j < GameConstants::NumMiniGameColumns; j++)
		{
			UMiniGameGridButtonWidget* widget = CreateWidget<UMiniGameGridButtonWidget>(this, GridButtonWidgetTemplate);
			GridPanel->AddChildToGrid(widget, i, j);
			widget->SetParentMiniGame(this);
		}

		//Bottom Grid
		for (int j = 0; j < GameConstants::NumMiniGameColumns; j++)
		{
			UMiniGameGridButtonWidget* widget = CreateWidget<UMiniGameGridButtonWidget>(this, BottomGridButtonWidgetTemplate);
			BottomGridPanel->AddChildToGrid(widget, i, j);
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
			if (GridPanel->GetChildIndex(hoveredButton) != -1)
			{
				FindHoveredGridButtons(GridPanel->GetChildIndex(hoveredButton));
			}
			else
			{
				FindHoveredGridButtons(BottomGridPanel->GetChildIndex(hoveredButton));
			}
		}
	}
}

void UMinigameWidget::OnButtonUnhovered(UButtonUserWidget* unhoveredButton)
{
	UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(unhoveredButton);
	if (button != nullptr)
	{
		ResetHoveredButtons();
	}
}

void UMinigameWidget::RotateShape()
{
	if (RotationSteps == 3)
	{
		RotationSteps = 0;
	}
	else
	{
		RotationSteps++;
	}

	if (LastAnchorIndex != -1)
	{
		FindHoveredGridButtons(LastAnchorIndex);
	}
}

void UMinigameWidget::FindHoveredGridButtons(int anchorIndex)
{
	if (ActivePieceButton != nullptr)
	{
		ResetHoveredButtons();

		//Find indices of buttons in shape
		TArray<int> indices;
		TArray<FVector2D> RelativeCoordinates;

		GenerateRotatedShape(RelativeCoordinates);
		int anchorX = anchorIndex % GameConstants::NumMiniGameColumns;
		int anchorY = anchorIndex / GameConstants::NumMiniGameColumns;

		for (int i = 0; i < RelativeCoordinates.Num(); i++)
		{
			int indexX = RelativeCoordinates[i].X + anchorX;
			int indexY = RelativeCoordinates[i].Y + anchorY;

			indices.Add(indexY * GameConstants::NumMiniGameColumns + indexX);
		}
		
		CheckIndiciesAreOnGrid(indices, anchorIndex);

		//Get button at each index and set style to hovered
		bool mouseIsOnShape = false;
		for (int i = 0; i < indices.Num(); i++)
		{
			//Check which layer is hovered
			UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(GridPanel->GetChildAt(indices[i]));
			if (button->Visibility == ESlateVisibility::Hidden)
			{
				button = Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(indices[i]));
			}
			HoveredGridButtons.Add(button);

			//Set style
			FButtonStyle style = button->Button->GetStyle();
			style.Normal = style.Hovered;
			button->Button->SetStyle(style);

			if (indices[i] == anchorIndex)
			{
				mouseIsOnShape = true;
			}
		}

		//If mouse isn't on shape set mouse hovered button's style to normal
		if (!mouseIsOnShape)
		{
			UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(GridPanel->GetChildAt(anchorIndex));
			if (button->Visibility == ESlateVisibility::Hidden)
			{
				button = Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(anchorIndex));
			}
			FButtonStyle style = button->Button->GetStyle();
			style.Hovered = style.Normal;
			button->Button->SetStyle(style);
		}
	}

	LastAnchorIndex = anchorIndex;
}

void UMinigameWidget::CheckIndiciesAreOnGrid(TArray<int>& indices, int& anchor)
{
	indices.Sort();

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

		if (abs(x1 - x2) > 2)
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
}

void UMinigameWidget::GenerateRotatedShape(TArray<FVector2D>& relativeCoordinates)
{
	relativeCoordinates.Add({ 0,0 });
	switch (ActivePieceButton->ActivePiece)
	{
	case EGamePieceType::Square:
		relativeCoordinates.Add({ 0,1 });
		relativeCoordinates.Add({ 1,1 });
		relativeCoordinates.Add({ 1,0 });
		break;
	case EGamePieceType::BigCorner:
		relativeCoordinates.Add({ -2,0 });
		relativeCoordinates.Add({ -1,0 });
		relativeCoordinates.Add({ 0,-1 });
		relativeCoordinates.Add({ 0,-2 });
		break;
	case EGamePieceType::SmallCorner:
		relativeCoordinates.Add({ 1,0 });
		relativeCoordinates.Add({ 0,-1 });
		break;
	case EGamePieceType::Line:
		relativeCoordinates.Add({ 0,1 });
		relativeCoordinates.Add({ 0,-1 });
		break;
	case EGamePieceType::L:
		relativeCoordinates.Add({ 1,0 });
		relativeCoordinates.Add({ 0,1 });
		relativeCoordinates.Add({ 0,2 });
		break;
	case EGamePieceType::T:
		relativeCoordinates.Add({ 0,1 });
		relativeCoordinates.Add({ 0,-1 });
		relativeCoordinates.Add({ 1,0 });
		break;
	}

	for (int i = 0; i < RotationSteps; i++)
	{
		for (int j = 0; j < relativeCoordinates.Num(); j++)
		{
			int newX = relativeCoordinates[j].Y * -1;
			int newY = relativeCoordinates[j].X;

			relativeCoordinates[j].Y = newY;
			relativeCoordinates[j].X = newX;
		}
	}
}

void UMinigameWidget::ResetHoveredButtons()
{
	for (int i = 0; i < HoveredGridButtons.Num(); i++)
	{
		HoveredGridButtons[i]->Button->SetStyle(HoveredGridButtons[i]->DefaultStyle);
	}
	HoveredGridButtons.Empty();
}
