// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DiggingGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API ADiggingGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	ADiggingGameModeBase();

protected:
	virtual void BeginPlay() override;

private:

	UPROPERTY() class ADinoCharacter* Character;
};
