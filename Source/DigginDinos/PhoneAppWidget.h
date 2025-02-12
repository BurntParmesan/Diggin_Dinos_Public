// Fill out your copyright notice in the Description page of Project Settings.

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

	class ADinoCharacter* character;

	void ToggleState();
	void SetState(EPhoneAppState newState);
protected:
	EPhoneAppState state;

};
