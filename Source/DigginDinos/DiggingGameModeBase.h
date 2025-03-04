// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DigSite.h"
#include "DiggingGameModeBase.generated.h"

class ADinoCharacter;
class CDigSiteManager;

UCLASS()
class DIGGINDINOS_API ADiggingGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	ADiggingGameModeBase();

	CDigSiteManager* GetDigSiteManager();

	UPROPERTY(EditAnyWhere, Category = "Templates")
	TSubclassOf<class ADigSite> DigSiteTemplate;

protected:
	virtual void BeginPlay() override;

private:

	UPROPERTY() class ADinoCharacter* Character;

	CDigSiteManager* DigSiteManager;
};
