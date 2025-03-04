// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PhoneAppWidget.generated.h"

UENUM(BlueprintType)
enum class EPhoneAppState : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Active			UMETA(DisplayName = "Active"),
	Inactive		UMETA(DisplayName = "Inactive")
};
/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UPhoneAppWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;

	virtual void Init();

	class UPhoneApp* parentApp;

	void ToggleState();
	void SetState(EPhoneAppState newState);
protected:
	EPhoneAppState state;

};
