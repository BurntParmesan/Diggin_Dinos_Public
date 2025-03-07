// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "PhoneApp.h"
#include "SettingsPhoneApp.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API USettingsPhoneApp : public UPhoneApp
{
	GENERATED_BODY()
	
public:
	///<summary>Sets default values for this app's properties.</summary>
	virtual void Init() override;
};
