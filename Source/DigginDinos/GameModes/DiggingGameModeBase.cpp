// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT
#include "DiggingGameModeBase.h"
#include "GameConstants.h"
#include "DinoCharacter.h"
#include "DigSiteManager.h"
#include "Math/UnrealMathUtility.h"

ADiggingGameModeBase::ADiggingGameModeBase(): 
	Character(nullptr),
	DigSiteManager(nullptr)
{
}

void ADiggingGameModeBase::BeginPlay()
{
	DigSiteManager = GetWorld()->SpawnActor<ADigSiteManager>(DigSiteManagerTemplate, FVector::Zero(), FRotator());
	
}

ADigSiteManager* ADiggingGameModeBase::GetDigSiteManager()
{
	return DigSiteManager;
}

