// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-5-2025: Added function comments -FT
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DigSiteManager.h"
#include "DiggingGameModeBase.generated.h"

class ADinoCharacter;
class ADinoController;
class CDigSiteManager;

UCLASS()
class DIGGINDINOS_API ADiggingGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	/// <summary>
	/// Constructor
	/// </summary>
	ADiggingGameModeBase();

	UPROPERTY(EditAnyWhere, Category = "Templates")
	TSubclassOf<ADigSiteManager> DigSiteManagerTemplate;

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

	virtual void PostLogin(APlayerController* NewPlayer) override;

private:

	UPROPERTY() ADinoCharacter* Character;
	UPROPERTY()
	TArray<ADinoController*> PlayerControllerList;
	ADigSiteManager* DigSiteManager;

public:
	UPROPERTY()
	int32 MaxPlayerNum;
};
