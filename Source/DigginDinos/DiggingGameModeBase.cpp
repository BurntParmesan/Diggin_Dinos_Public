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
	//FActorSpawnParameters SpawnParams;
	//SpawnParams.Owner = this;
	//Character = GetWorld()->SpawnActor<ADinoCharacter>(ADinoCharacter::StaticClass(), FVector(0, 0, 100), FRotator(), SpawnParams);

	DigSiteManager = new CDigSiteManager(GetWorld(), DigSiteTemplate);
}

CDigSiteManager* ADiggingGameModeBase::GetDigSiteManager()
{
	return DigSiteManager;
}