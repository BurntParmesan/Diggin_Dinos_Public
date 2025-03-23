// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "DigSiteManager.h"
#include "DiggingGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API ADiggingGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	public:
		ADiggingGameStateBase();
	/// <summary>
/// Returns the digsite manager
/// </summary>
/// <returns>A reference to the digsite manager</returns>
	ADigSiteManager* GetDigSiteManager();

protected:
	/// <summary>
	/// Instanciates digsite manager
	/// </summary>
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnyWhere, Category = "Templates")
	TSubclassOf<ADigSiteManager> DigSiteManagerTemplate;
private:
	ADigSiteManager* DigSiteManager;
};
