// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "DinoCharacterState.generated.h"

/**
 * 
 */

class UMinigameWidget;

UCLASS()
class DIGGINDINOS_API ADinoCharacterState : public APlayerState
{
	GENERATED_BODY()
	

public:
	ADinoCharacterState();

	UMinigameWidget* GetMinigame();
	void SetMinigame(UMinigameWidget* minigame);

private:
	UMinigameWidget* Minigame = nullptr;
};
