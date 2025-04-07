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

UCLASS()
class DIGGINDINOS_API UPhoneAppWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	/// <summary>
	/// creates all necessary widgets
	/// </summary>
	virtual void NativeConstruct() override;
	/// <summary>
	/// initializes the app widgets values
	/// </summary>
	virtual void Init();

	class UPhoneApp* parentApp;

	/// <summary>
	/// switches between active and inactive based on the phones current state
	/// </summary>
	void ToggleState();

	/// <summary>
	/// Sets the phones state
	/// </summary>
	/// <param name="newState">The EPhoneAppState to switch to</param>
	void SetState(EPhoneAppState newState);

	/// <summary>
/// Gets the phones state
/// </summary>
/// <param name="newState">The EPhoneAppState</param>
	EPhoneAppState GetState() { return state; };
protected:
	EPhoneAppState state;

};
