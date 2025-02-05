// Fill out your copyright notice in the Description page of Project Settings.

#include "DiggingGameModeBase.h"
#include "GameConstants.h"
#include "DinoCharacter.h"
#include "Math/UnrealMathUtility.h"

ADiggingGameModeBase::ADiggingGameModeBase(): 
	Character(nullptr)
{
}

void ADiggingGameModeBase::BeginPlay()
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	Character = GetWorld()->SpawnActor<ADinoCharacter>(ADinoCharacter::StaticClass(), FVector(0, 0, 100), FRotator(), SpawnParams);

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

FVector ADiggingGameModeBase::GetEmptyDigSiteSpawnPoint(EDigSiteType type)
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

bool ADiggingGameModeBase::IsDigSiteSpawnPointEmpty(FVector position, EDigSiteType type)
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

void ADiggingGameModeBase::SpawnDigSite(FVector position, EDigSiteType type)
{
	ADigSite* DigSite = GetWorld()->SpawnActor<ADigSite>(DigSiteTemplate, position, FRotator());
	DigSite->SetDigSiteType(type);
	DigSites[type].Add(DigSite);
}

void ADiggingGameModeBase::MoveDigSite(ADigSite* DigSite)
{
	EDigSiteType type = DigSite->GetDigSiteType();

	FVector newPos = GetEmptyDigSiteSpawnPoint(type);

	DigSite->SetActorLocation(newPos);
}

ADigSite* ADiggingGameModeBase::GetNearestDigSiteToPlayer(ADinoCharacter* Player)
{
	ADigSite* NearestSite = DigSites[EDigSiteType::Beach][0];
	float DistToNearestSite = Player->GetDistanceTo(NearestSite);

	for (auto pair : DigSites)
	{
		for (int i = 0; i < pair.Value.Num(); i++)
		{
			float dist = Player->GetDistanceTo(pair.Value[i]);

			if (dist < DistToNearestSite)
			{
				NearestSite = pair.Value[i];
				DistToNearestSite = dist;
			}
		}
	}
	return NearestSite;
}

void ADiggingGameModeBase::StartMiniGame(ADigSite* DigSite)
{
	//TODO Trigger Minigame

	MoveDigSite(DigSite);
}

