// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenuWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()
public:

	/// <summary>
	/// Initlaizes and binds all widgets
	/// </summary>
	void NativeConstruct() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* NewGameBtn = nullptr;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* LoadGameBtn = nullptr;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* QuitGameBtn = nullptr;
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	class UWidgetAnimation* Slide;

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	class UWidgetAnimation* SlideOut;

	/// <summary>
	/// Sets the parent widget
	/// </summary>
	/// <param name="InParentMenu">The new parent</param>
	void SetParent(class UMainMenuContainerWidget* InParentMenu);


	/// <summary>
	/// triggers when the widget is switched to
	/// </summary>
	UFUNCTION()
	void OnShow();

	UPROPERTY()
	class UMainMenuContainerWidget* ParentMenu;

protected:

	/// <summary>
	/// Triggered when the host button is clicked, goes to the host server screen
	/// </summary>
	UFUNCTION()
	void NewButtonClicked();

	/// <summary>
	/// Triggered when the join button is clicked, goes to the server selection screen
	/// </summary>
	UFUNCTION()
	void LoadButtonClicked();

	/// <summary>
	/// triggered when the quit button is clicked, closes the game
	/// </summary>
	UFUNCTION()
	void QuitButtonClicked();

	UPROPERTY()
	FWidgetAnimationDynamicEvent HostGameDelegate;
	UPROPERTY()
	FWidgetAnimationDynamicEvent JoinGameDelegate;
};
