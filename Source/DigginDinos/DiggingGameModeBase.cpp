// Fill out your copyright notice in the Description page of Project Settings.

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