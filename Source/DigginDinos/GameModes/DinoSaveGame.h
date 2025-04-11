// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log:
//	3-17-2025: Initial creation - QS

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ArtifactList.h"
#include "DinoSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UDinoSaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:
	UDinoSaveGame();

	UPROPERTY(VisibleAnywhere, Category = Basic)
	FString SaveSlotName;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	uint32 UserIndex;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	TArray<EArtifactType> Artifacts;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int Money;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	bool HasCompletedTutorial = false;
};
