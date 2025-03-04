// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Chris Schwarz
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - CS

#pragma once

#include "CoreMinimal.h"
#include "ButtonUserWidget.h"
#include "CharCustomButtonWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UCharCustomButtonWidget : public UButtonUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

protected:
	virtual void OnClicked() override;
};
