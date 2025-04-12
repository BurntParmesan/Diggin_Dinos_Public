// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	4-11-2025: Added comment block at top -FT
//	4-4-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "MessageListItemData.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UMessageListItemData : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite)
	FString PlayerName;

	UPROPERTY(BlueprintReadWrite)
	FString Message;

};
