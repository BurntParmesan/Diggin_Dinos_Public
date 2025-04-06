// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "USessionListItemUserWidget.h"
#include "SessionListItemData.h"
#include "Components/TextBlock.h"

void UUSessionListItemUserWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UUSessionListItemUserWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
    USessionListItemData* SessionData = Cast<USessionListItemData>(ListItemObject);
    if (SessionData)
    {
        SessionNameText->SetText(FText::FromString(SessionData->SessionName));
        PlayerCountText->SetText(FText::FromString(FString::FromInt(SessionData->PlayerCount)));
        MaxPlayersText->SetText(FText::FromString(FString::FromInt(SessionData->MaxPlayers)));
    }
}

void UUSessionListItemUserWidget::SetItemSelected(bool IsSelected)
{
	//highlight here or smth
}
