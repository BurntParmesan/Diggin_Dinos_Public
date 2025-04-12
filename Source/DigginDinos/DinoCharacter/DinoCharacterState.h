// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-18-2025: Updated to account for networking -FT
//  3-5-2025: Added function summaries -FT
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "ArtifactList.h"
#include "DinoCharacterState.generated.h"

class UMinigameWidget;
class UDinoSaveGame;

class AMinigame;
class ATutorialManager;
UCLASS()
class DIGGINDINOS_API ADinoCharacterState : public APlayerState
{
	GENERATED_BODY()
	

public:
	/// <summary>
/// Initializes the characters components and properties
/// </summary>
	ADinoCharacterState();

	/// <summary>
	/// Returns the current minigame
	/// </summary>
	/// <returns>A UMinigamewidget pointer to the current minigame</returns>
	AMinigame* GetMinigame();

	/// <summary>
	/// sets the current minigame
	/// </summary>
	/// <param name="minigame">A UMinigameWidget pointer to store </param>
	void SetMinigame(AMinigame* minigame);
	/// <summary>
	/// Saves artifact data to the player's save file
	/// </summary>
	/// <param name="artifact"> artifact to save</param>
	/// <param name="numCoins">coins to add to save</param>
	void SaveArtifact(EArtifactType artifact, int numCoins = 0);

	/// <summary>
	/// Triggered when minigame is replicated
	/// </summary>
	UFUNCTION()
	void OnRepSetMinigame();

	/// <summary>
	/// adds to the players money count
	/// </summary>
	/// <param name="money">the amount to add</param>
	void AddMoney(int money);

	/// <summary>
	/// substracts from the players money count
	/// </summary>
	/// <param name="money">the amount to substract</param>
	/// <returns>if substraction was successful</returns>
	bool SubtractMoney(int money);

	/// <summary>
	/// sets the players savefile HasCompletedTutorial value
	/// </summary>
	/// <param name="state">the value to set it to</param>
	void SetTutorialCompletion(bool state);


	/// <summary>
	/// saves the player's game to the system
	/// </summary>
	void AsyncSaveGame();


	/// <summary>
	/// updates the minigame when a button is pressed
	/// </summary>
	UFUNCTION(Server, Reliable)
	void Server_UpdatePressedButtons();

	/// <summary>
	/// updates the other player's piece counts
	/// </summary>
	/// <param name="piecesRemaining">Indices in this array should represent an EGamePieceType value. Where the ints are the number of pieces of that type.</param>
	/// <param name="wasCalledByPlayer1"></param>
	UFUNCTION(Server, Reliable)
	void Server_UpdateOtherPlayerPieces(const TArray<int>& piecesRemaining, const bool wasCalledByPlayer1);

	/// <summary>
	/// updates the minigame to show which pieces are hovered
	/// </summary>
	/// <param name="indices">The indices of the hovered buttons. Buttons on the bottom grid should be (index + gridsize)</param>
	UFUNCTION(Server, Reliable)
	void Server_UpdateHoveredButtons(const TArray<int>& indices);

	/// <summary>
	/// Only used to sync minigame if player 2 joins after player 1 has started playing.
	/// </summary>
	/// <param name="indices">The indices of the cleared buttons. Buttons on the bottom grid should be (index + gridsize)</param>
	UFUNCTION(Server, Reliable)
	void Server_SyncPressedButtons(const TArray<int>& indices);

	/// <summary>
	/// sets properties to be replicated
	/// </summary>
	/// <param name="OutLifetimeProps"></param>
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	void SaveDelegateFunction(const FString& SlotName, const int32 UserIndex, bool bSuccess);
	void HideAutoSaveIcon();

	UPROPERTY(ReplicatedUsing = OnRepSetMinigame)
	AMinigame* Minigame;

	UPROPERTY()
	UDinoSaveGame* SaveGame = nullptr;

public:

	UPROPERTY(Replicated)
	class ADigSite* TrackedDigSite;

	UPROPERTY(Replicated)
	bool IsPhoneOpen;

	UMinigameWidget* MinigameWidget;

	ATutorialManager* TutorialManager;

};
