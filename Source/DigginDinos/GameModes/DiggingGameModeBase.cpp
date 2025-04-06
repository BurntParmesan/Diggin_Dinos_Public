// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT
#include "DiggingGameModeBase.h"
#include "GameConstants.h"
#include "DinoCharacter.h"
#include "DigSiteManager.h"
#include "DinoController.h"
#include "Math/UnrealMathUtility.h"
#include <Kismet/GameplayStatics.h>
#include <DinoCharacterState.h>
#include "DinoCharacter.h"

ADiggingGameModeBase::ADiggingGameModeBase(): 
	Character(nullptr)
{
}

void ADiggingGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	MaxPlayerNum = FCString::Atoi(*(UGameplayStatics::ParseOption(OptionsString, "MaxNumPlayers")));
}

void ADiggingGameModeBase::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	ADinoController* dino = Cast<ADinoController>(NewPlayer);
	if (dino) {
		PlayerControllerList.Add(dino);
		//Cast<ADinoCharacter>(dino->GetCharacter())->MC_SetNameplateText(dino->GetPlayerState<ADinoCharacterState>()->GetPlayerName());
	}
}



