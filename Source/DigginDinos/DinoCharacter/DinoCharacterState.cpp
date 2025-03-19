// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT


#include "DinoCharacterState.h"
#include "MinigameWidget.h"
#include "DinoSaveGame.h"
#include "Kismet/GameplayStatics.h"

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

void ADinoCharacterState::LoadGame()
{
    if (UDinoSaveGame* loadedGame = Cast<UDinoSaveGame>(UGameplayStatics::LoadGameFromSlot("TestSaveSlot", 0)))
    {
        SaveGame = loadedGame;
    }
    else
    {
        SaveGame = Cast<UDinoSaveGame>(UGameplayStatics::CreateSaveGameObject(UDinoSaveGame::StaticClass()));
    }
}

void ADinoCharacterState::AsyncSaveGame()
{

}


