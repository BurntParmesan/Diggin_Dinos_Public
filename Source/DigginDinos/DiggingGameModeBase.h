// Fill out your copyright notice in the Description page of Project Settings.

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
