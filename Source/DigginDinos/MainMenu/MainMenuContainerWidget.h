// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenuContainerWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UMainMenuContainerWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidget))
	class UWidgetSwitcher* WidgetSwitcher;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> MainMenuWidgetTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> ServerSelectionWidgetTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> HostServerWidgetTemplate;

	/// <summary>
	/// Hides all other widgets and reveals the main menu
	/// </summary>
	UFUNCTION(BlueprintCallable)
	void ShowMainMenu();

	/// <summary>
	/// Hides all other widgets and reveals the server selector
	/// </summary>
	UFUNCTION(BlueprintCallable)
	void ShowServerSelector();

	/// <summary>
	/// hides all other widgets and reveals the hosting screen
	/// </summary>
	UFUNCTION(BlueprintCallable)
	void ShowHostServer();


protected:

	/// <summary>
	/// Initializes and binds all widgets
	/// </summary>
	virtual void NativeConstruct() override;
	class UMainMenuWidget* MainMenuWidget;
	class UServerSelectionWidget* ServerSelectionWidget;
	class UHostServerWidget* HostServerWidget;
};
