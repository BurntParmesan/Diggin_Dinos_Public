// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-18-2025: Updated to account for networking -FT

#include "DiggingGameStateBase.h"

ADiggingGameStateBase::ADiggingGameStateBase():
	DigSiteManager(nullptr)
{
}

ADigSiteManager* ADiggingGameStateBase::GetDigSiteManager()
{
	return DigSiteManager;
}

void ADiggingGameStateBase::BeginPlay()
{
	Super::BeginPlay();
	DigSiteManager = GetWorld()->SpawnActor<ADigSiteManager>(DigSiteManagerTemplate, FVector::Zero(), FRotator());
	ChatManager = GetWorld()->SpawnActor<AChatManager>(ChatManagerTemplate, FVector::Zero(), FRotator());
}
