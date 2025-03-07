// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PhoneContainerWidget.generated.h"


class UButton;
class UPhoneWidget;
class UOverlay;
UCLASS()
class DIGGINDINOS_API UPhoneContainerWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	/// <summary>
	/// Sets up the phone related widgets
	/// </summary>
	virtual void NativeConstruct() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> PhoneToggleButton;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UPhoneWidget> PhoneWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UOverlay> CollapsedBoneMeterOverlay;

	/// <summary>
	/// hides or unhides the phone related widgets based on the phones current visibility
	/// </summary>
	UFUNCTION()
	void ToggleState();


};
