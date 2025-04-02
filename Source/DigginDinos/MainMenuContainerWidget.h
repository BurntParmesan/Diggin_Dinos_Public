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

	UFUNCTION(BlueprintCallable)
	void ShowMainMenu();

	UFUNCTION(BlueprintCallable)
	void ShowServerSelector();

	UFUNCTION(BlueprintCallable)
	void ShowHostServer();


protected:
	virtual void NativeConstruct() override;
	class UMainMenuWidget* MainMenuWidget;
	class UServerSelectionWidget* ServerSelectionWidget;
	class UHostServerWidget* HostServerWidget;
};
