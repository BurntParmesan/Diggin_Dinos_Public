// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NameplateWidget.generated.h"

/**
 * 
 */
class UTextBlock;
UCLASS()
class DIGGINDINOS_API UNameplateWidget : public UUserWidget
{
	GENERATED_BODY()
public:

	 void Init();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> PlayerNameTextBox;

	/// <summary>
	/// Sets PlayerNameTextBox to the provided text
	/// </summary>
	/// <param name="newName"></param>
	UFUNCTION()
	void SetNameText(FText newName);

	UPROPERTY()
	class ADinoCharacter* character;
};
