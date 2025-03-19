// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//  3-5-2025: Added function summaries -FT
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "DinoCharacterState.generated.h"


class UMinigameWidget;
class UDinoSaveGame;

UCLASS()
class DIGGINDINOS_API ADinoCharacterState : public APlayerState
{
	GENERATED_BODY()
	

public:
	ADinoCharacterState();
	/// <summary>
	/// Returns the current minigame
	/// </summary>
	/// <returns>A UMinigamewidget pointer to the current minigame</returns>
	UMinigameWidget* GetMinigame();

	/// <summary>
	/// sets the current minigame
	/// </summary>
	/// <param name="minigame">A UMinigameWidget pointer to store </param>
	void SetMinigame(UMinigameWidget* minigame);

	void LoadGame();
	void AsyncSaveGame();

private:
	UMinigameWidget* Minigame = nullptr;
	UDinoSaveGame* SaveGame = nullptr;
};
