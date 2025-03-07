// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added function comments -FT
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "PhoneApp.h"
#include "ClosetPhoneApp.generated.h"

/**
 *
 */

UENUM(BlueprintType)
enum class EClosetState : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Active			UMETA(DisplayName = "Active"),
	Inactive		UMETA(DisplayName = "Inactive")
};

UCLASS(Blueprintable)
class DIGGINDINOS_API UClosetPhoneApp : public UPhoneApp
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<class UClosetPhoneAppWidget> ClosetWidgetTemplate;

	virtual void Init() override;

	UFUNCTION()
	EClosetState GetState() { return ClosetState; }

protected:
	EClosetState ClosetState;
	UClosetPhoneAppWidget* ClosetWidget;
};