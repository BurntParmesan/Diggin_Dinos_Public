// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DigSite.h"
#include "DiggingGameModeBase.generated.h"

class ADinoCharacter;

UCLASS()
class DIGGINDINOS_API ADiggingGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	ADiggingGameModeBase();

	UPROPERTY(EditAnyWhere, Category = "Templates")
	TSubclassOf<class ADigSite> DigSiteTemplate;

	void StartMiniGame(ADigSite* DigSite);
	ADigSite* GetNearestDigSiteToPlayer(ADinoCharacter* Player);

protected:
	virtual void BeginPlay() override;

	FVector GetEmptyDigSiteSpawnPoint(EDigSiteType type);
	bool IsDigSiteSpawnPointEmpty(FVector position, EDigSiteType type);
	void SpawnDigSite(FVector position, EDigSiteType type);
	void MoveDigSite(ADigSite* DigSite);

private:

	UPROPERTY() class ADinoCharacter* Character;

	TMap<EDigSiteType, TArray<ADigSite*>> DigSites;
};
