// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "MessageListItemWidget.h"
#include "MessageListItemData.h"
#include "Components/RichTextBlock.h"

void UMessageListItemWidget::NativeConstruct()
{
	Super::NativeConstruct();

}

void UMessageListItemWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
    UMessageListItemData* MessageData = Cast<UMessageListItemData>(ListItemObject);
    if (MessageData)
    {
        MessageText->SetText(FText::FromString( "<Name>" +MessageData->PlayerName + "</>: " + MessageData->Message));
    }
}
