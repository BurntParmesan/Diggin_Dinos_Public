// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "USessionListItemUserWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UUSessionListItemUserWidget : public UUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
public:

	/// <summary>
	/// initializes and binds all widgets
	/// </summary>
	virtual void NativeConstruct() override;


	/// <summary>
	/// sets the values of the widget based on the provided object
	/// </summary>
	/// <param name="ListItemObject">the data</param>
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* SessionNameText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* PlayerCountText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* MaxPlayersText;

	/// <summary>
	/// Triggered when the item is selected
	/// </summary>
	/// <param name="IsSelected"></param>
	void SetItemSelected(bool IsSelected);
};
