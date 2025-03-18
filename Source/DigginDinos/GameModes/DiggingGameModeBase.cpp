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

ADiggingGameModeBase::ADiggingGameModeBase(): 
	Character(nullptr),
	DigSiteManager(nullptr)
{
}

void ADiggingGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	MaxPlayerNum = FCString::Atoi(*(UGameplayStatics::ParseOption(OptionsString, "MaxNumPlayers")));

	DigSiteManager = GetWorld()->SpawnActor<ADigSiteManager>(DigSiteManagerTemplate, FVector::Zero(), FRotator());

	
	
}

void ADiggingGameModeBase::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	ADinoController* dino = Cast<ADinoController>(NewPlayer);
	if (dino) {
		PlayerControllerList.Add(dino);
	}
}

ADigSiteManager* ADiggingGameModeBase::GetDigSiteManager()
{
	return DigSiteManager;
}

