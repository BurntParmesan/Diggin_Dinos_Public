// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT


#include "DinoCharacterState.h"
#include "MinigameWidget.h"
#include "Engine/World.h"
#include "DiggingGameStateBase.h"
#include <Net/UnrealNetwork.h>
#include "Minigame.h"
#include "DinoCharacter.h"

ADinoCharacterState::ADinoCharacterState()
{
	bReplicates = true;
	IsPhoneOpen = false;
}

AMinigame* ADinoCharacterState::GetMinigame()
{
    return Minigame;
}

void ADinoCharacterState::SetMinigame(AMinigame* minigame)
{
	
    Minigame = minigame;

}

void ADinoCharacterState::OnRepSetPlayerName()
{
	Cast<ADinoCharacter>(GetPlayerController()->GetCharacter())->MC_SetNameplateText(PlayerName);
}

void ADinoCharacterState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{

	// Call the Super
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Add properties to replicated for the derived class
	DOREPLIFETIME(ADinoCharacterState, PlayerName);
	DOREPLIFETIME(ADinoCharacterState, TrackedDigSite);
	DOREPLIFETIME(ADinoCharacterState, Minigame);
	DOREPLIFETIME(ADinoCharacterState, IsPhoneOpen);
}
