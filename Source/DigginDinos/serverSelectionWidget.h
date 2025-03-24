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

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* HostButton = nullptr;

	//UPROPERTY(meta = (BindWidget))
	//class UTextBlock* SearchProgress;


protected:
	UFUNCTION()
	void BackButtonClicked();
	UFUNCTION()
	void RefreshButtonClicked();

	UFUNCTION()
	void JoinButtonClicked();
	UFUNCTION()
	void SearchForSessions();

	UFUNCTION()
	void HostButtonClicked();

	UFUNCTION()
	void OnItemClicked(UObject* ClickedItem);

	UPROPERTY(meta = (BindWidget))

	class UListView* SessionListView;

	UObject* LastSelectedItem = nullptr;

	UPROPERTY()
	class UMainMenuContainerWidget* ParentMenu;
public:
	void OnFindSessionsComplete(FString Str, int32 Pc, int32 Mc);

	void EnableRefresh();

	void SetParent(class UMainMenuContainerWidget* InParentMenu);

	void RefreshMenu();

};
