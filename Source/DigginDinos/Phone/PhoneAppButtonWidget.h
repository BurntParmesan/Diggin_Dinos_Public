// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ButtonUserWidget.h"
#include "PhoneAppButtonWidget.generated.h"

UCLASS()
class DIGGINDINOS_API UPhoneAppButtonWidget : public UButtonUserWidget
{
	GENERATED_BODY()
public:
	/// <summary>
/// creates all necessary widget components
/// </summary>
	virtual void NativeConstruct() override;

	class UPhoneApp* parentApp;
	class UPhoneWidget* phone;

protected:
	
	/// <summary>
	/// Launches the app associated to this button.
	/// </summary>
	virtual void OnClicked() override;

};
