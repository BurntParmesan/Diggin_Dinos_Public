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
	UPROPERTY(BlueprintReadWrite)
	FString SessionName;
};
