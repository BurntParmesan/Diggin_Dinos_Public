// Fill out your copyright notice in the Description page of Project Settings.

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
