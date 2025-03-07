// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PhoneWidget.generated.h"


UENUM(BlueprintType)
enum class EPhoneState : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Active			UMETA(DisplayName = "Active"),
	Inactive		UMETA(DisplayName = "Inactive")
};
class UUniformGridPanel;
class UPhoneApp;
class UOverlay;
UCLASS()
class DIGGINDINOS_API UPhoneWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TArray<TSubclassOf<UPhoneApp>> AppTemplates;

	//UI Eelements
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> GridPanel;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UOverlay> AppCanvas;

	UPROPERTY()
	class UPhoneContainerWidget* containerWidget;

	/// <summary>
	/// Changes the phones current state
	/// </summary>
	/// <param name="newState">the state to change the phone to</param>
	UFUNCTION()
	void SetState(EPhoneState newState);
	/// <summary>
	/// toggles the phones state between active and inactive
	/// </summary>
	UFUNCTION()
	void ToggleState();
	/// <summary>
	/// closes any apps that might be open on the phone. 
	/// </summary>
	UFUNCTION()
	void CloseAllApps();

	/// <summary>
	/// configures the phone, it's apps, and their buttons.
	/// </summary>
	UFUNCTION()
	void Init();
protected:
	UPROPERTY()
	EPhoneState state;
	UPROPERTY()
	TArray<UPhoneApp*> Apps;
};
