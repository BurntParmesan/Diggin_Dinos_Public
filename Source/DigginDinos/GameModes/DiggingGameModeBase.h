// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-18-2025: Updated to account for networking -FT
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


UCLASS()
class DIGGINDINOS_API ADiggingGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	/// <summary>
	/// Constructor
	/// </summary>
	ADiggingGameModeBase();
protected:

	virtual void BeginPlay() override;

	/// <summary>
	/// Triggered when a player logs in, adds them to the PlayerControllerList
	/// </summary>
	/// <param name="NewPlayer">the new player</param>
	virtual void PostLogin(APlayerController* NewPlayer) override;

private:

	UPROPERTY()
	TArray<ADinoController*> PlayerControllerList;

public:
	UPROPERTY()
	int32 MaxPlayerNum;
};
