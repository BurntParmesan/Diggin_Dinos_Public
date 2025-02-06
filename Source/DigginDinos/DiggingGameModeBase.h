// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DigSite.h"
#include "DiggingGameModeBase.generated.h"

class ADinoCharacter;
class ADigSiteManager;

UCLASS()
class DIGGINDINOS_API ADiggingGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	ADiggingGameModeBase();

	ADigSiteManager* GetDigSiteManager();
	void SetDigSiteManager(ADigSiteManager* manager);

protected:
	virtual void BeginPlay() override;

private:

	UPROPERTY() class ADinoCharacter* Character;

	ADigSiteManager* DigSiteManager;
};
