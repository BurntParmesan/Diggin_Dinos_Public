// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HostServerWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UHostServerWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void NativeConstruct() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* HostServerButton = nullptr;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* BackButton = nullptr;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UEditableTextBox* ServerNameTextBox = nullptr;

	UFUNCTION()
	void HostButtonClicked();
	UFUNCTION()

	void SetParent(class UMainMenuContainerWidget* InParentMenu);
	UFUNCTION()

	void BackButtonClicked();

protected:
	UPROPERTY()
	class UMainMenuContainerWidget* ParentMenu;
};
