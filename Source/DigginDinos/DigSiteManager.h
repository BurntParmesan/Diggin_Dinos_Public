// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - QS

#pragma once

#include "CoreMinimal.h"
#include "DigSite.h"

class ADinoCharacter;

class DIGGINDINOS_API CDigSiteManager
{
public:
	CDigSiteManager(UWorld* world, TSubclassOf<class ADigSite> digSiteTemplate);
	~CDigSiteManager();

	void StartMiniGame(ADigSite* DigSite);

	ADigSite* GetNearestValidDigSiteToPlayer(ADinoCharacter* Player);

protected:
	FVector GetEmptyDigSiteSpawnPoint(EDigSiteType type);
	bool IsDigSiteSpawnPointEmpty(FVector position, EDigSiteType type);
	void SpawnDigSite(FVector position, EDigSiteType type);
	void MoveDigSite(ADigSite* DigSite);

private:
	TMap<EDigSiteType, TArray<ADigSite*>> DigSites;
	UWorld* World;
	TSubclassOf<class ADigSite> DigSiteTemplate;
};
