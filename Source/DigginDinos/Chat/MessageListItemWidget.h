// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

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
	virtual void NativeConstruct() override;

	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;

	UPROPERTY(meta = (BindWidget))
	class URichTextBlock* MessageText;
};
