// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "SessionListItemData.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API USessionListItemData : public UObject
{
	GENERATED_BODY()
public:
	//This is most likely the player's name
	UPROPERTY(BlueprintReadWrite)
	FString SessionName;

	UPROPERTY(BlueprintReadWrite)
	int32 PlayerCount;

	UPROPERTY(BlueprintReadWrite)
	int32 MaxPlayers;
};
