// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "serverSelectionWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UServerSelectionWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void NativeConstruct() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* BackButton = nullptr;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* RefreshButton = nullptr;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* JoinButton = nullptr;

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	class UWidgetAnimation* Slide;

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	class UWidgetAnimation* SlideOut;

protected:

	/// <summary>
	/// Triggered when the back button is clicked, goes to the main screen
	/// </summary>
	UFUNCTION()
	void BackButtonClicked();

	/// <summary>
	/// Triggered when the refresh button is clicked, searches for sessions
	/// </summary>
	UFUNCTION()
	void RefreshButtonClicked();

	/// <summary>
	/// Triggered when the join button is clicked, joins the selected session
	/// </summary>
	UFUNCTION()
	void JoinButtonClicked();

	/// <summary>
	/// Searches for sessions
	/// </summary>
	UFUNCTION()
	void SearchForSessions();

	/// <summary>
	/// Selects  a session to join
	/// </summary>
	/// <param name="ClickedItem">the session</param>
	UFUNCTION()
	void OnItemClicked(UObject* ClickedItem);

	/// <summary>
	/// Joins a selected session
	/// </summary>
	UFUNCTION()
	void JoinGame();

	UPROPERTY(meta = (BindWidget))
	class UListView* SessionListView;

	UObject* LastSelectedItem = nullptr;

	UPROPERTY()
	class UMainMenuContainerWidget* ParentMenu;

	UPROPERTY()
	FWidgetAnimationDynamicEvent BackButtonDelegate;
	UPROPERTY()
	FWidgetAnimationDynamicEvent JoinGameDelegate;

public:

	/// <summary>
	/// triggered once the session search is complete, adds to sessionListView
	/// </summary>
	/// <param name="Str">server name</param>
	/// <param name="Pc">player count</param>
	/// <param name="Mc">max players</param>
	void OnFindSessionsComplete(FString Str, int32 Pc, int32 Mc);

	/// <summary>
	/// enables the refresh button
	/// </summary>
	void EnableRefresh();

	/// <summary>
	/// sets the parent widget
	/// </summary>
	/// <param name="InParentMenu">the new parent</param>
	void SetParent(class UMainMenuContainerWidget* InParentMenu);

	/// <summary>
	/// Triggered when the widget is revealed
	/// </summary>
	UFUNCTION()
	void OnShow();

};
