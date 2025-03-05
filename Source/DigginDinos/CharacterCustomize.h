// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
//#include "ButtonUserWidget.h"
#include "CharacterCustomize.generated.h"

class UButtonUserWidget;

UENUM(BlueprintType)
enum class EDinoType : uint8
{
	Unknown	UMETA(DisplayName = "Unknown"),
	TRex	UMETA(DisplayName = "TRex"),
	Diplo	UMETA(DisplayName = "Diplo"),
	Tric	UMETA(DisplayName = "Tric")
};

UENUM(BlueprintType)
enum class EDinoColour : uint8
{
	Unknown	UMETA(DisplayName = "Unknown"),
	Red		UMETA(DisplayName = "Red"),
	Green	UMETA(DisplayName = "Green"),
	Blue	UMETA(DisplayName = "Blue")
};

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UCharacterCustomize : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = ButtonWidget)
	TSubclassOf<UUserWidget> ColourButtonWidget;

	void OnButtonClicked(UButtonUserWidget* pressedButton);

private:
	UButtonUserWidget* RedButton = nullptr;
	UButtonUserWidget* GreenButton = nullptr;
	UButtonUserWidget* BlueButton = nullptr;

	EDinoType CurrentDinoType = EDinoType::Unknown;
	EDinoColour CurrentDinoColour = EDinoColour::Unknown;
};
