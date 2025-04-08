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

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	class UWidgetAnimation* Slide;

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	class UWidgetAnimation* SlideOut;

	UFUNCTION()
	void OnShow();

	UFUNCTION()
	void HostButtonClicked();
	UFUNCTION()

	void SetParent(class UMainMenuContainerWidget* InParentMenu);
	UFUNCTION()

	void BackButtonClicked();

	UFUNCTION()
	void HostServer();
protected:
	UPROPERTY()
	class UMainMenuContainerWidget* ParentMenu;

	UPROPERTY()
	FWidgetAnimationDynamicEvent BackButtonDelegate;
	UPROPERTY()
	FWidgetAnimationDynamicEvent HostGameDelegate;
};
