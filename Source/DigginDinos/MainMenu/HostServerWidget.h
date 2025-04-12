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
	/// <summary>
	/// Initializes and binds all widgets
	/// </summary>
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

	/// <summary>
	/// triggered when container switches to this
	/// </summary>
	UFUNCTION()
	void OnShow();

	/// <summary>
	/// triggered when host button is clicked
	/// </summary>
	UFUNCTION()
	void HostButtonClicked();

	/// <summary>
	/// Sets the parent container
	/// </summary>
	/// <param name="InParentMenu">the new parent</param>
	UFUNCTION()
	void SetParent(class UMainMenuContainerWidget* InParentMenu);

	/// <summary>
	/// Triggered when the back button is clicked
	/// </summary>
	UFUNCTION()
	void BackButtonClicked();

	/// <summary>
	/// Calls the Gmae instance to host a new session
	/// </summary>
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
