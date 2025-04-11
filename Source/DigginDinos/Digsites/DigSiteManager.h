// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-4-2025: Initial creation - QS

#pragma once

#include "CoreMinimal.h"
#include "DigSite.h"
#include "GameConstants.h"
#include "DigSiteManager.generated.h"

class ADinoCharacter;

UCLASS()
class DIGGINDINOS_API ADigSiteManager : public AActor
{
	GENERATED_BODY()

public:
	ADigSiteManager();

	/// <summary>
	/// Creates a new minigame, passes its pointer to the player's ADinoCharacterState and moves the dig site.
	/// </summary>
	/// <param name="DigSite"> The digsite that was interacted with to start the minigame</param>
	/// <param name="Player"> The player that started the minigame</param>
	class AMinigame* GetMinigame(ADigSite* DigSite, ADinoCharacter* Player);

	/// <param name="Player"></param>
	/// <returns>The nearest digsite to the player that is farther than validDistance</returns>
	ADigSite* GetNearestValidDigSiteToPlayer(ADinoCharacter* Player, float validDistance = GameConstants::DigSiteMinDetectionDistance);

	/// <summary>
	/// Places the digsite in an empty spawn point and hides it
	/// </summary>
	/// <param name="DigSite">the digsite to move</param>
	void MoveDigSite(ADigSite* DigSite);

	UPROPERTY(EditAnyWhere, Category = "Templates")
	TSubclassOf<class ADigSite> DigSiteTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Templates")
	TSubclassOf<UUserWidget> MinigameWidgetTemplate;

protected:
	virtual void BeginPlay() override;

	/// <param name="type">The type of spawn point to return</param>
	/// <returns>An empty spawnpoint of the given type</returns>
	FVector GetEmptyDigSiteSpawnPoint(EDigSiteType type);

	/// <param name="position">the spawnpoint to check</param>
	/// <param name="type">the type of spawnpoint to check</param>
	/// <returns>true if spawnpoint is empty, false if digsite isn't empty</returns>
	bool IsDigSiteSpawnPointEmpty(FVector position, EDigSiteType type);

	/// <summary>
	/// Creates a new digsite
	/// </summary>
	/// <param name="position">the position to spawn the digsite</param>
	/// <param name="type">the type of digsite to spawn</param>
	void SpawnDigSite(FVector position, EDigSiteType type);

private:
	TMap<EDigSiteType, TArray<ADigSite*>> DigSites;
};
