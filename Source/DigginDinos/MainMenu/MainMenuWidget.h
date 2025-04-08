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


	void SetParent(class UMainMenuContainerWidget* InParentMenu);

	UFUNCTION()
	void OnShow();

	UPROPERTY()
	class UMainMenuContainerWidget* ParentMenu;

protected:
	UFUNCTION()
	void NewButtonClicked();
	UFUNCTION()
	void LoadButtonClicked();

	UFUNCTION()
	void QuitButtonClicked();

	UPROPERTY()
	FWidgetAnimationDynamicEvent HostGameDelegate;
	UPROPERTY()
	FWidgetAnimationDynamicEvent JoinGameDelegate;
};
