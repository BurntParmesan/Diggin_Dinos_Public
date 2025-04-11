// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-7-2025: Initial creation - QS

#include "MinigameWidget.h"
#include "Styling/SlateTypes.h"
#include "Styling/SlateBrush.h"
#include "Components/GridPanel.h"
#include "Components/UniformGridPanel.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/CanvasPanel.h"
#include "MiniGameGridButtonWidget.h"
#include "MiniGamePieceButtonWidget.h"
#include "GameConstants.h"
#include "GameFramework/GameState.h"
#include "GameFramework/PlayerState.h"
#include "DinoCharacterState.h"
#include "DinoController.h"
#include "ArtifactList.h"
#include "DigSite.h"
#include "Minigame.h"
#include "TutorialManager.h"
#include <DinoCharacter.h>

void UMinigameWidget::NativeConstruct()
{
	Super::NativeConstruct();

	//Populate grid panels with buttons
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

		//Artifact Grid
		for (int j = 0; j < GameConstants::NumMiniGameColumns; j++)
		{
			UMiniGameGridButtonWidget* widget = CreateWidget<UMiniGameGridButtonWidget>(this, ArtifactGridButtonWidgetTemplate);
			ArtifactGridPanel->AddChildToGrid(widget, i, j);
			widget->SetParentMiniGame(this);
			widget->bIsArtifact = true;
			widget->SetVisibility(ESlateVisibility::Hidden);
		}
	}

	//Save piece buttons from widget into map
	TArray<UWidget*> pieceButtons = PieceButtonGridPanel->GetAllChildren();
	for (int i = 0; i < pieceButtons.Num(); i++)
	{
		UMiniGamePieceButtonWidget* button = Cast<UMiniGamePieceButtonWidget>(pieceButtons[i]);
		PieceButtons.Add(button->ActivePiece, button);
		button->SetParentMiniGame(this);
	}

	////Randomize which pieces the player gets for this minigame
	//for (int i = 0; i < GameConstants::NumInitialMiniGamePieces; i++)
	//{
	//	EGamePieceType randPiece = EGamePieceType(FMath::RandRange(1, GameConstants::NumMiniGamePieceTypes));
	//	PieceButtons[randPiece]->SetPieceCount(PieceButtons[randPiece]->GetPieceCount() + 1);
	//}

	//PiecesRemaining = GameConstants::NumInitialMiniGamePieces;
}

void UMinigameWidget::Init(AMinigame* pminigameData)
{
	//This is the new func for building the ui, will combine nativeConstruct and GenerateArtifacts
	this->minigameData = pminigameData;

	//setting piece widgets
	TArray<UWidget*> pieceButtons = PieceButtonGridPanel->GetAllChildren();
	for (int i = 0; i < pieceButtons.Num(); i++)
	{
		UMiniGamePieceButtonWidget* button = Cast<UMiniGamePieceButtonWidget>(pieceButtons[i]);
		button->SetPieceData((EGamePieceType)i, minigameData->Pieces[i]);
	}

	//syncing hidden buttons for player 2
	if (minigameData->NumPlayers == 2)
	{
		for (int i = 0; i < minigameData->HiddenButtonIndices.Num(); i++)
		{
			if (minigameData->HiddenButtonIndices[i] < GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows)
			{
				GridPanel->GetChildAt(minigameData->HiddenButtonIndices[i])->SetVisibility(ESlateVisibility::Hidden);
			}
			else
			{
				BottomGridPanel->GetChildAt(minigameData->HiddenButtonIndices[i] - GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows)->SetVisibility(ESlateVisibility::Hidden);
			}
		}
	}

	//adding artifacts
	for (int i = 0; i < minigameData->ArtifactIndices.Num(); i++)
	{
		UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(minigameData->ArtifactIndices[i]));
		ArtifactGridButtons.Add(button);

		UMiniGameGridButtonWidget* widget = Cast<UMiniGameGridButtonWidget>(ArtifactGridPanel->GetChildAt(minigameData->ArtifactIndices[i]));
		widget->SetColorAndOpacity(FLinearColor::Red);
		widget->SetVisibility(ESlateVisibility::HitTestInvisible);

		//display the artifact's position on the top two layers for debugging
		if (ArtifactDebugDisplay == true)
		{
			Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(minigameData->ArtifactIndices[i]))->SetColorAndOpacity(FLinearColor::Green);
			Cast<UMiniGameGridButtonWidget>(GridPanel->GetChildAt(minigameData->ArtifactIndices[i]))->SetColorAndOpacity(FLinearColor::Green);
		}
	}

	//adding coins
	for (int i = 0; i < minigameData->CoinIndices.Num(); i++)
	{
		UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(ArtifactGridPanel->GetChildAt(minigameData->CoinIndices[i]));
		if (button && button->Visibility == ESlateVisibility::Hidden)
		{
			CoinGridButtons.Add(Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(minigameData->CoinIndices[i])));
			button->SetColorAndOpacity(FLinearColor::White);
			button->SetVisibility(ESlateVisibility::HitTestInvisible);

			if (ArtifactDebugDisplay == true)
			{
				Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(minigameData->CoinIndices[i]))->SetColorAndOpacity(FLinearColor::Green);
				Cast<UMiniGameGridButtonWidget>(GridPanel->GetChildAt(minigameData->CoinIndices[i]))->SetColorAndOpacity(FLinearColor::Green);
			}
		}
	}

	ArtifactType = minigameData->Artifact;
}

void UMinigameWidget::OnButtonPressed(UButtonUserWidget* pressedButton)
{
	if (minigameData->isThisClientsTurn)
	{
		//Check if the pressed button is a piece button
		UMiniGamePieceButtonWidget* pieceButton = Cast<UMiniGamePieceButtonWidget>(pressedButton);
		if (pieceButton != nullptr)
		{
			//If we already have a piece button pressed reset it
			if (ActivePieceButton != nullptr)
			{
				ActivePieceButton->SetColorAndOpacity(ActivePieceButton->BaseColor);
			}

			//If the new button has pieces remaining make it the active button
			if (pieceButton->GetPieceCount() > 0)
			{
				ActivePieceButton = pieceButton;
				pieceButton->SetColorAndOpacity(pieceButton->PressedColor);
			}

			if (PlayerCharacterState->TutorialManager)
			{
				PlayerCharacterState->TutorialManager->SetTutorialStage(ETutorialStage::RotateBlock);
			}

		}
		//If the pressed button isn't a piece button check if we have an active piece button
		else if (ActivePieceButton != nullptr)
		{
			//check if the pressed button is a grid button
			UMiniGameGridButtonWidget* gridButton = Cast<UMiniGameGridButtonWidget>(pressedButton);
			if (gridButton != nullptr)
			{
				for (int i = 0; i < HoveredGridButtons.Num(); i++)
				{
					HoveredGridButtons[i]->SetVisibility(ESlateVisibility::Hidden);

					//if theres only 1 player store buttons to hide when initializing player 2
					if (minigameData->NumPlayers == 1)
					{
						int buttonIndex = GridPanel->GetChildIndex(HoveredGridButtons[i]);
						if (buttonIndex != -1)
						{
							minigameData->HiddenButtonIndices.Add(buttonIndex);
						}
						else
						{
							buttonIndex = BottomGridPanel->GetChildIndex(HoveredGridButtons[i]);
							if (buttonIndex != -1)
							{
								minigameData->HiddenButtonIndices.Add(buttonIndex + GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows);
							}
						}

						PlayerCharacterState->Server_SyncPressedButtons(minigameData->HiddenButtonIndices);
					}
					
					//check if we found a coin
					for (int j = 0; j < CoinGridButtons.Num(); j++)
					{
						if (HoveredGridButtons[i] == CoinGridButtons[j])
						{
							NumCoinsRevealed++;
						}
					}
				}

				//If the entire artifact is revealed end the minigame
				for (int i = 0; i < ArtifactGridButtons.Num(); i++)
				{
					if (ArtifactGridButtons[i]->Visibility != ESlateVisibility::Hidden)
					{
						break;
					}
					else if (i == ArtifactGridButtons.Num() - 1)
					{
						EndMinigame(true);
					}
				}

				//reset our hovered buttons and active piece button
				HoveredGridButtons.Empty();
				ActivePieceButton->SetPieceCount(ActivePieceButton->GetPieceCount() - 1);
				ActivePieceButton->SetColorAndOpacity(ActivePieceButton->BaseColor);

				minigameData->Pieces[(int)ActivePieceButton->ActivePiece] -= 1;

				ActivePieceButton = nullptr;

				PlayerCharacterState->Server_UpdatePressedButtons();
				PlayerCharacterState->Server_UpdateOtherPlayerPieces(minigameData->Pieces, minigameData->isPlayer1);

				minigameData->PiecesRemaining--;
				if (minigameData->PiecesRemaining == 0)
				{
					//this should be moved to the data class
					EndMinigame(false);
				}

				if (PlayerCharacterState->TutorialManager)
				{
					PlayerCharacterState->TutorialManager->SetTutorialStage(ETutorialStage::EndTutorial);
				}
			}
		}
	}
}

void UMinigameWidget::SetPressedButtonsFromServer()
{

	for (int i = 0; i < HoveredGridButtons.Num(); i++)
	{
		HoveredGridButtons[i]->SetVisibility(ESlateVisibility::Hidden);

		//check if we found a coin
		for (int j = 0; j < CoinGridButtons.Num(); j++)
		{
			if (HoveredGridButtons[i] == CoinGridButtons[j])
			{
				NumCoinsRevealed++;
			}
		}
	}

	//If the entire artifact is revealed end the minigame
	for (int i = 0; i < ArtifactGridButtons.Num(); i++)
	{
		if (ArtifactGridButtons[i]->Visibility != ESlateVisibility::Hidden)
		{
			break;
		}
		else if (i == ArtifactGridButtons.Num() - 1)
		{
			EndMinigame(true);
		}
	}

	//reset our hovered buttons and active piece button
	HoveredGridButtons.Empty();
	//ActivePieceButton->SetPieceCount(ActivePieceButton->GetPieceCount() - 1);
	//ActivePieceButton->SetColorAndOpacity(ActivePieceButton->BaseColor);
	//ActivePieceButton = nullptr;

	minigameData->PiecesRemaining--;
	if (minigameData->PiecesRemaining == 0)
	{
		//this should be moved to the data class
		EndMinigame(false);
	}
}

void UMinigameWidget::SetOtherPlayersPiecesFromServer(TArray<int> piecesRemaining, bool wasCalledByPlayer1)
{
	if (wasCalledByPlayer1 != minigameData->isPlayer1)
	{
		minigameData->OtherPlayerPieces = piecesRemaining;

		TArray<UWidget*> pieceText = OtherPlayerPiecePanel->GetAllChildren();
		for (int i = 0; i < pieceText.Num(); i++)
		{
			UTextBlock* text = Cast<UTextBlock>(pieceText[i]);
			text->SetText(FText::FromString(FString::FromInt(piecesRemaining[i])));
		}
	}
}

void UMinigameWidget::SetCharacterState(ADinoCharacterState* state)
{
	PlayerCharacterState = state;
}

void UMinigameWidget::OnButtonHovered(UButtonUserWidget* hoveredButton)
{
	if (ActivePieceButton != nullptr)
	{
		//check if hovered button is a grid button
		UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(hoveredButton);
		if (button != nullptr)
		{
			//check which grid panel contains the hovered button and use it to populate the array of hovered buttons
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
	//when a button is unhovered reset our hovered buttons
	UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(unhoveredButton);
	if (button != nullptr)
	{
		ResetHoveredButtons();
		TArray<int> emptyArray;
		PlayerCharacterState->Server_UpdateHoveredButtons(emptyArray);
	}
}

void UMinigameWidget::RotateShape()
{
	//each step is 90 degrees so we reset if we try to go above 3
	if (RotationSteps == 3)
	{
		RotationSteps = 0;
	}
	else
	{
		RotationSteps++;
	}

	//update our hovered buttons using the new rotation
	if (LastAnchorIndex != -1)
	{
		FindHoveredGridButtons(LastAnchorIndex);
	}

	if (PlayerCharacterState->TutorialManager)
	{
		PlayerCharacterState->TutorialManager->SetTutorialStage(ETutorialStage::ClickGrid);
	}
}

void UMinigameWidget::SetHoveredButtonsFromServer(TArray<int> indices)
{
	if (minigameData->NumPlayers == 2)
	{
		ResetHoveredButtons();

		int gridSize = GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows;

		for (int i = 0; i < indices.Num(); i++)
		{
			UMiniGameGridButtonWidget* button;
			if (indices[i] < gridSize)
			{
				button = Cast<UMiniGameGridButtonWidget>(GridPanel->GetChildAt(indices[i]));
			}
			else
			{
				button = Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(indices[i] - gridSize));
			}

			HoveredGridButtons.Add(button);

			//Set style
			FButtonStyle style = button->Button->GetStyle();
			style.Normal = style.Hovered;
			button->Button->SetStyle(style);
		}
	}
}

void UMinigameWidget::FindHoveredGridButtons(int anchorIndex)
{
	if (ActivePieceButton != nullptr)
	{
		ResetHoveredButtons();

		//Find indices of buttons in the shape based on the active piece button and mouse position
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
		
		minigameData->CheckIndiciesAreOnGrid(indices, anchorIndex);

		//Get the button at each index and set its style to hovered
		TArray<int> ServerHoveredIndices;
		bool mouseIsOnShape = false;
		for (int i = 0; i < indices.Num(); i++)
		{
			//Check which layer is hovered
			UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(GridPanel->GetChildAt(indices[i]));
			if (button->Visibility == ESlateVisibility::Hidden)
			{
				button = Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(indices[i]));
				ServerHoveredIndices.Add(indices[i] + GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows);
			}
			else
			{
				ServerHoveredIndices.Add(indices[i]);
			}
			HoveredGridButtons.Add(button);

			if (minigameData->NumPlayers == 2)
			{
				PlayerCharacterState->Server_UpdateHoveredButtons(ServerHoveredIndices);
			}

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
//void UMinigameWidget::CheckIndiciesAreOnGrid(TArray<int>& indices, int& anchor)
//{
//	indices.Sort();
//
//	//Check if shape loops horizontally
//	for (int i = 0; i < indices.Num() - 1; i++)
//	{
//		//Get x coordinate of a pair of indicies
//		int x1 = indices[i] % GameConstants::NumMiniGameColumns;
//		int x2 = indices[i + 1] % GameConstants::NumMiniGameColumns;
//
//		//Flip x values if negative
//		if (x1 < 0)
//			x1 += GameConstants::NumMiniGameColumns - 1;
//
//		if (x2 < 0)
//			x2 += GameConstants::NumMiniGameColumns - 1;
//
//		//if the x coordinates are too far apart they must be looping around the edge of the grid so we move them back onto the grid
//		if (abs(x1 - x2) > 2)
//		{
//			//use the anchor's x position to determine which way to move the shape 
//			int mouseX = anchor % GameConstants::NumMiniGameColumns;
//			if (mouseX > GameConstants::NumMiniGameColumns / 2)
//			{
//				for (int j = 0; j < indices.Num(); j++)
//				{
//					indices[j]--;
//				}
//			}
//			else
//			{
//				for (int j = 0; j < indices.Num(); j++)
//				{
//					indices[j]++;
//				}
//			}
//			i = -1;
//		}
//	}
//
//	//Check if indicies are too high or low
//	//if the indicies are outside the range of the array move them 
//	//only works because we sorted the array at the top of the function
//	while (indices[0] < 0)
//	{
//		for (int i = 0; i < indices.Num(); i++)
//		{
//			indices[i] += GameConstants::NumMiniGameColumns;
//		}
//	}
//
//	while (indices[indices.Num() - 1] > GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows - 1)
//	{
//		for (int i = 0; i < indices.Num(); i++)
//		{
//			indices[i] -= GameConstants::NumMiniGameColumns;
//		}
//	}
//}
//
//void UMinigameWidget::GenerateArtifacts(ADigSite* digsite)
//{
//	ArtifactList::Artifact artifact;
//
//	//get a random artifact from a drop table based on the digsite type
//	switch (digsite->GetDigSiteType())
//	{
//	case EDigSiteType::Jungle:
//		artifact = ArtifactList::JungleTable[FMath::RandRange(0, ArtifactList::JungleTable.Num() - 1)];
//		break;
//	case EDigSiteType::Beach:
//		artifact = ArtifactList::BeachTable[FMath::RandRange(0, ArtifactList::BeachTable.Num() - 1)];
//		break;
//	case EDigSiteType::Field:
//		artifact = ArtifactList::FieldTable[FMath::RandRange(0, ArtifactList::FieldTable.Num() - 1)];
//		break;
//	case EDigSiteType::Mountain:
//		artifact = ArtifactList::MountainTable[FMath::RandRange(0, ArtifactList::MountainTable.Num() - 1)];
//		break;
//	}
//
//	int artifactOffset = FMath::RandRange(0, GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows);
//	TArray<int> indices;
//	
//	//use the relative coordinates from the selected artifact and the random offset to place the artifact on the grid
//	for (int i = 0; i < artifact.RelativeCoords.Num(); i++)
//	{
//		int index = artifact.RelativeCoords[i].Y * GameConstants::NumMiniGameColumns + artifact.RelativeCoords[i].X;
//		indices.Add(index + artifactOffset);
//	}
//
//	CheckIndiciesAreOnGrid(indices, artifactOffset);
//
//	//this is the ui part
//
//	//find the button that correlates to each index and set its colour and visibility
//	for (int i = 0; i < indices.Num(); i++)
//	{
//		UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(indices[i]));
//		ArtifactGridButtons.Add(button);
//
//		UMiniGameGridButtonWidget* widget = Cast<UMiniGameGridButtonWidget>(ArtifactGridPanel->GetChildAt(indices[i]));
//		widget->SetColorAndOpacity(FLinearColor::Red);
//		widget->SetVisibility(ESlateVisibility::HitTestInvisible);
//
//		//display the artifact's position on the top two layers for debugging
//		if (ArtifactDebugDisplay == true)
//		{
//			Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(indices[i]))->SetColorAndOpacity(FLinearColor::Green);
//			Cast<UMiniGameGridButtonWidget>(GridPanel->GetChildAt(indices[i]))->SetColorAndOpacity(FLinearColor::Green);
//		}
//	}
//
//	//add a random number of coins to the grid
//	int numCoins = FMath::RandRange(0, GameConstants::MaxCoinsPerMinigame);
//	for (int i = 0; i < numCoins; i++)
//	{
//		int index = FMath::RandRange(0, GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows);
//		UMiniGameGridButtonWidget* button = Cast<UMiniGameGridButtonWidget>(ArtifactGridPanel->GetChildAt(index));
//		//don't add a coin to a location that already has part of an artifact
//		if (button->Visibility == ESlateVisibility::Hidden)
//		{
//			CoinGridButtons.Add(button);
//			button->SetColorAndOpacity(FLinearColor::White);
//			button->SetVisibility(ESlateVisibility::HitTestInvisible);
//
//			if (ArtifactDebugDisplay == true)
//			{
//				Cast<UMiniGameGridButtonWidget>(BottomGridPanel->GetChildAt(index))->SetColorAndOpacity(FLinearColor::Green);
//				Cast<UMiniGameGridButtonWidget>(GridPanel->GetChildAt(index))->SetColorAndOpacity(FLinearColor::Green);
//			}
//		}
//	}
//}

	
void UMinigameWidget::GenerateRotatedShape(TArray<FVector2D>& relativeCoordinates)
{
	//hard coded coordinates for each shape around (0,0)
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

	//rotate based on the player input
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

void UMinigameWidget::EndMinigame(bool foundArtifact)
{
	TArray<APlayerState*> players = GetWorld()->GetGameState()->PlayerArray;

	//remove the minigame pointer from any playerstate that contains it
	for (APlayerState* player : players)
	{
		ADinoCharacterState* dinoPlayer = Cast<ADinoCharacterState>(player);
		if (dinoPlayer->MinigameWidget == this)
		{
			Cast<ADinoCharacter>(dinoPlayer->GetOwningController()->GetCharacter())->EndMinigame();
			if (foundArtifact)
			{
				dinoPlayer->SaveArtifact(ArtifactType, NumCoinsRevealed);
			}
			else if (NumCoinsRevealed > 0)
			{
				dinoPlayer->AddMoney(NumCoinsRevealed);
				dinoPlayer->AsyncSaveGame();
			}

			Cast<ADinoController>(dinoPlayer->GetPlayerController())->EndMinigame();
			dinoPlayer->SetMinigame(nullptr);
		}
		
		if (dinoPlayer->TrackedDigSite)
		{
			dinoPlayer->TrackedDigSite->SetOwner(dinoPlayer);
			dinoPlayer->TrackedDigSite;
			dinoPlayer->TrackedDigSite = nullptr;
		}
	}

	//destroy minigame
	RemoveFromViewport();
	Destruct();
}
