// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-15-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "PhoneApp.h"
#include "ArtifactPhoneApp.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UArtifactPhoneApp : public UPhoneApp
{
	GENERATED_BODY()
	
public:
	 virtual void Init() override;
protected:

};
