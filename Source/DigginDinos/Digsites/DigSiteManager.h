// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - QS

#pragma once

#include "CoreMinimal.h"
#include "DigSite.h"
#include "DigSiteManager.generated.h"

class ADinoCharacter;

UCLASS()
class DIGGINDINOS_API ADigSiteManager : public AActor
{
	GENERATED_BODY()

public:
	ADigSiteManager();

	void StartMiniGame(ADigSite* DigSite, ADinoCharacter* Player);

	ADigSite* GetNearestValidDigSiteToPlayer(ADinoCharacter* Player);

	UPROPERTY(EditAnyWhere, Category = "Templates")
	TSubclassOf<class ADigSite> DigSiteTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Templates")
	TSubclassOf<UUserWidget> MinigameWidgetTemplate;

protected:
	virtual void BeginPlay() override;

	FVector GetEmptyDigSiteSpawnPoint(EDigSiteType type);
	bool IsDigSiteSpawnPointEmpty(FVector position, EDigSiteType type);
	void SpawnDigSite(FVector position, EDigSiteType type);
	void MoveDigSite(ADigSite* DigSite);

private:
	TMap<EDigSiteType, TArray<ADigSite*>> DigSites;
};
