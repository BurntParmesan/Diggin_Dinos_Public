// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-7-2025: Initial creation - QS

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ArtifactList.h"
#include <Minigame.h>
#include "MinigameWidget.generated.h"


class UGridPanel;
class UUniformGridPanel;
class UButtonUserWidget;
class UMiniGamePieceButtonWidget;
class UMiniGameGridButtonWidget;
class ADigSite;
class ADinoCharacterState;
class UCanvasPanel;
class UImage;
UCLASS()
class DIGGINDINOS_API UMinigameWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;
	UFUNCTION()
	void Init(AMinigame* minigameData);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UGridPanel> GridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UGridPanel> BottomGridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UGridPanel> ArtifactGridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> PieceButtonGridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UCanvasPanel> OtherPlayerPiecePanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UImage> Tutorial1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UImage> Tutorial2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UImage> Tutorial3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UUserWidget> GridButtonWidgetTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UUserWidget> BottomGridButtonWidgetTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UUserWidget> ArtifactGridButtonWidgetTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool ArtifactDebugDisplay;

	void OnButtonPressed(UButtonUserWidget* pressedButton);
	void OnButtonHovered(UButtonUserWidget* hoveredButton);
	void OnButtonUnhovered(UButtonUserWidget* unhoveredButton);

	/// <summary>
	/// Updates the minigame's shape rotation amount and generates the new shape
	/// </summary>
	void RotateShape();

	/// <summary>
	/// Selects a random artifact based on the dig site type and places it randomly on the grid.
	/// Places a random number of coins on the grid.
	/// Only used to pass in the digsite when a minigame is initialized.
	/// </summary>
	/// <param name="digsite">determines the drop table of the artifact</param>
	//void GenerateArtifacts(ADigSite* digsite);

	/// <summary>
	/// Should only be called from the multicast function in the minigame data class.
	/// </summary>
	/// <param name="indices"> The indices of the hovered buttons. Buttons on the bottom grid should be (index + gridsize)</param>
	void SetHoveredButtonsFromServer(TArray<int> indices);

	/// <summary>
	/// Should only be called from the multicast function in the minigame data class.
	/// </summary>
	void SetPressedButtonsFromServer();

	/// <summary>
	/// Should only be called from the multicast function in the minigame data class.
	/// </summary>
	/// <param name="piecesRemaining">Indices in this array should represent an EGamePieceType value. Where the ints are the number of pieces of that type.</param>
	/// <param name="wasCalledByPlayer1"></param>
	void SetOtherPlayersPiecesFromServer(TArray<int> piecesRemaining, bool wasCalledByPlayer1);

	void SetCharacterState(ADinoCharacterState* state);

protected:

	/// <summary>
	/// Places the rotated active piece on the grid at the anchor index and saves the hovered buttons to HoveredGridButtons.
	/// </summary>
	/// <param name="anchorIndex"> the grid location to place the shape</param>
	void FindHoveredGridButtons(int anchorIndex);

	///// <summary>
	///// confirms that the given indices are valid and not looping horizontally
	///// </summary>
	///// <param name="indices"> A TArray of ints containing the indices to be checked. Will be edited if the indices are invalid </param>
	///// <param name="anchor"> The anchor position of the shape</param>
	//void CheckIndiciesAreOnGrid(TArray<int>& indices, int& anchor);

	/// <summary>
	/// Populates the given array with the pre-rotated relative coordinates of the current active shape
	/// </summary>
	/// <param name="relativeCoordinates"> an empty TArray of FVector2Ds to be populated </param>
	void GenerateRotatedShape(TArray<FVector2D>& relativeCoordinates);

	/// <summary>
	/// Resets style of hovered buttons and clears the HoveredGridButtons array
	/// </summary>
	void ResetHoveredButtons();

	/// <summary>
	/// Removes the minigame pointer from any ADinoCharacterState that has it and destroys the minigame
	/// </summary>
	void EndMinigame(bool foundArtifact);

	UMiniGamePieceButtonWidget* ActivePieceButton = nullptr;
	TMap<EGamePieceType, UMiniGamePieceButtonWidget*> PieceButtons;
	TArray<UMiniGameGridButtonWidget*> HoveredGridButtons;

	//an array of buttons on the bottom grid that are checked to see if the artifact is revealed. The artifact image is displayed by the ArtifactGrid
	TArray<UMiniGameGridButtonWidget*> ArtifactGridButtons;
	TArray<UMiniGameGridButtonWidget*> CoinGridButtons;

	int RotationSteps = 0;
	int LastAnchorIndex = -1;
	//int PiecesRemaining = 0;

	AMinigame* minigameData;
	ADinoCharacterState* PlayerCharacterState;

	EArtifactType ArtifactType;
	int NumCoinsRevealed = 0;
};
