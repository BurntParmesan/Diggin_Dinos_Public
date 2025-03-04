// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - QS



#include "DigSiteManager.h"
#include "GameConstants.h"
#include "DinoCharacter.h"
#include "Math/UnrealMathUtility.h"

CDigSiteManager::CDigSiteManager(UWorld* world, TSubclassOf<class ADigSite> digSiteTemplate):
	World(world),
	DigSiteTemplate(digSiteTemplate)
{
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

CDigSiteManager::~CDigSiteManager()
{
}

FVector CDigSiteManager::GetEmptyDigSiteSpawnPoint(EDigSiteType type)
{
	FVector pos;
	int index;
	while (true)
	{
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

bool CDigSiteManager::IsDigSiteSpawnPointEmpty(FVector position, EDigSiteType type)
{
	for (int i = 0; i < DigSites[type].Num(); i++)
	{
		if (position == DigSites[type][i]->GetActorLocation())
		{
			return false;
		}
	}
	return true;
}

void CDigSiteManager::SpawnDigSite(FVector position, EDigSiteType type)
{
	ADigSite* DigSite = World->SpawnActor<ADigSite>(DigSiteTemplate, position, FRotator());
	DigSite->SetDigSiteType(type);
	DigSites[type].Add(DigSite);
}

void CDigSiteManager::MoveDigSite(ADigSite* DigSite)
{
	EDigSiteType type = DigSite->GetDigSiteType();

	FVector newPos = GetEmptyDigSiteSpawnPoint(type);

	DigSite->SetActorLocation(newPos);
}

ADigSite* CDigSiteManager::GetNearestValidDigSiteToPlayer(ADinoCharacter* Player)
{
	ADigSite* NearestSite = nullptr;
	float DistToNearestSite = GameConstants::DigSiteMinDetectionDistance * 100;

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

void CDigSiteManager::StartMiniGame(ADigSite* DigSite)
{
	//TODO Trigger Minigame

	MoveDigSite(DigSite);
}
