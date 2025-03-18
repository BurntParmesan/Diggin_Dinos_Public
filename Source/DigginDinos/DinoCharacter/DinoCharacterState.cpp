// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT


#include "DinoCharacterState.h"
#include "MinigameWidget.h"
#include "Engine/World.h"
#include "DiggingGameStateBase.h"

ADinoCharacterState::ADinoCharacterState()
{

}

UMinigameWidget* ADinoCharacterState::GetMinigame()
{
    return Minigame;
}

void ADinoCharacterState::SetMinigame(UMinigameWidget* minigame)
{
    Minigame = minigame;
}
