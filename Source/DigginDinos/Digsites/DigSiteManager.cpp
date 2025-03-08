// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-4-2025: Initial creation - QS



#include "DigSiteManager.h"
#include "GameConstants.h"
#include "DinoCharacter.h"
#include "Math/UnrealMathUtility.h"
#include "MinigameWidget.h"
#include "DinoCharacterState.h"

ADigSiteManager::ADigSiteManager()
{
	
}

void ADigSiteManager::BeginPlay()
{
	Super::BeginPlay();

	//Initialize Dig Site Map
	DigSites.Add(EDigSiteType::Beach, TArray<ADigSite*>());
	DigSites.Add(EDigSiteType::Field, TArray<ADigSite*>());
	DigSites.Add(EDigSiteType::Mountain, TArray<ADigSite*>());
	DigSites.Add(EDigSiteType::Jungle, TArray<ADigSite*>());

	//Spawn Dig Sites
	for (int i = 0; i < GameConstants::BeachNumDigSites; i++)
	{
		SpawnDigSite(GetEmptyDigSiteSpawnPoint(EDigSiteType::Beach), EDigSiteType::Beach);
	}

	for (int i = 0; i < GameConstants::FieldNumDigSites; i++)
	{
		SpawnDigSite(GetEmptyDigSiteSpawnPoint(EDigSiteType::Field), EDigSiteType::Field);
	}

	for (int i = 0; i < GameConstants::MountainNumDigSites; i++)
	{
		SpawnDigSite(GetEmptyDigSiteSpawnPoint(EDigSiteType::Mountain), EDigSiteType::Mountain);
	}

	for (int i = 0; i < GameConstants::JungleNumDigSites; i++)
	{
		SpawnDigSite(GetEmptyDigSiteSpawnPoint(EDigSiteType::Jungle), EDigSiteType::Jungle);
	}
}

FVector ADigSiteManager::GetEmptyDigSiteSpawnPoint(EDigSiteType type)
{
	FVector pos;
	int index;
	while (true)
	{
		//gets a random spawn point of the right type
		switch (type)
		{
		case EDigSiteType::Beach:
			index = FMath::RandRange(0, GameConstants::BeachDigSiteLocations.Num() - 1);
			pos = GameConstants::BeachDigSiteLocations[index];
			break;
		case EDigSiteType::Field:
			index = FMath::RandRange(0, GameConstants::FieldDigSiteLocations.Num() - 1);
			pos = GameConstants::FieldDigSiteLocations[index];
			break;
		case EDigSiteType::Mountain:
			index = FMath::RandRange(0, GameConstants::MountainDigSiteLocations.Num() - 1);
			pos = GameConstants::MountainDigSiteLocations[index];
			break;
		case EDigSiteType::Jungle:
			index = FMath::RandRange(0, GameConstants::JungleDigSiteLocations.Num() - 1);
			pos = GameConstants::JungleDigSiteLocations[index];
			break;
		}

		if (IsDigSiteSpawnPointEmpty(pos, type))
		{
			return pos;
		}
	}
}

bool ADigSiteManager::IsDigSiteSpawnPointEmpty(FVector position, EDigSiteType type)
{
	//loop through all dig sites of the given type and check if any are in the given location
	for (int i = 0; i < DigSites[type].Num(); i++)
	{
		if (position == DigSites[type][i]->GetActorLocation())
		{
			return false;
		}
	}
	return true;
}

void ADigSiteManager::SpawnDigSite(FVector position, EDigSiteType type)
{
	ADigSite* DigSite = GetWorld()->SpawnActor<ADigSite>(DigSiteTemplate, position, FRotator());
	DigSite->SetDigSiteType(type);
	DigSites[type].Add(DigSite);
}

void ADigSiteManager::MoveDigSite(ADigSite* DigSite)
{
	EDigSiteType type = DigSite->GetDigSiteType();

	FVector newPos = GetEmptyDigSiteSpawnPoint(type);

	//moves the dig site to a new empty spawn point and hides it
	DigSite->SetActorLocation(newPos);
	DigSite->ResetDigSite();
}

ADigSite* ADigSiteManager::GetNearestValidDigSiteToPlayer(ADinoCharacter* Player)
{
	ADigSite* NearestSite = nullptr;
	float DistToNearestSite = GameConstants::DigSiteMinDetectionDistance * 100;

	//loops through all digsites and returns the closest one to the player that is farther than the minimum detection distance
	for (auto pair : DigSites)
	{
		for (int i = 0; i < pair.Value.Num(); i++)
		{
			float dist = Player->GetDistanceTo(pair.Value[i]);

			if (dist < DistToNearestSite && dist > GameConstants::DigSiteMinDetectionDistance)
			{
				NearestSite = pair.Value[i];
				DistToNearestSite = dist;
			}
		}
	}
	return NearestSite;
}

void ADigSiteManager::StartMiniGame(ADigSite* DigSite, ADinoCharacter* Player)
{
	UMinigameWidget* minigame = CreateWidget<UMinigameWidget>(GetWorld(), MinigameWidgetTemplate);

	Cast<ADinoCharacterState>(Player->GetPlayerState())->SetMinigame(minigame);

	minigame->AddToViewport();

	minigame->GenerateArtifacts(DigSite);

	MoveDigSite(DigSite);
}
