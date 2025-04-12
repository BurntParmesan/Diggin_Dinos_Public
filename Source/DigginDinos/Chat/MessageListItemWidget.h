// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	4-11-2025: Added comment block at top -FT
//	4-4-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "MessageListItemWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UMessageListItemWidget : public UUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
public:
	/// <summary>
	/// Creates and binds all widget components
	/// </summary>
	virtual void NativeConstruct() override;

	/// <summary>
	/// sets the messagetext based on the list object provided
	/// </summary>
	/// <param name="ListItemObject">the message data</param>
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;

	UPROPERTY(meta = (BindWidget))
	class URichTextBlock* MessageText;
};
