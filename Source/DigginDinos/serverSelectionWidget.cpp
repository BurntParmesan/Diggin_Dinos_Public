// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "serverSelectionWidget.h"
#include "DiggingGameInstance.h"
#include "Components/Button.h"
#include "Components/ListView.h"
#include "Kismet/GameplayStatics.h"
#include "USessionListItemUserWidget.h"
#include "SessionListItemData.h"

void UserverSelectionWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (HostButton)
	{
		HostButton->OnClicked.AddDynamic(this, &UserverSelectionWidget::HostButtonClicked);
	}
	if (JoinButton)
	{
		JoinButton->OnClicked.AddDynamic(this, &UserverSelectionWidget::JoinButtonClicked);
	}
	if (RefreshButton)
	{
		RefreshButton->OnClicked.AddDynamic(this, &UserverSelectionWidget::RefreshButtonClicked);
	}
	if (SessionListView)
	{
		SessionListView->OnItemClicked().AddUObject(this, &UserverSelectionWidget::OnItemClicked);
	}
}

void UserverSelectionWidget::SearchForSessions()
{
	UDiggingGameInstance* GameInstance = Cast<UDiggingGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		if (RefreshButton && SessionListView)
		{
			RefreshButton->SetIsEnabled(false);
			SessionListView->ClearListItems();
			SessionListView->RequestRefresh();
			GameInstance->FindGames(this);
			//if (SearchProgress)
			//{
			//	SearchProgress->SetVisibility(ESlateVisibility::Visible);
			//}
			JoinButton->SetIsEnabled(false);
		}
	}

}

void UserverSelectionWidget::BackButtonClicked()
{
	//go back to main menu
}

void UserverSelectionWidget::RefreshButtonClicked()
{
	JoinButton->SetIsEnabled(false);
	RefreshButton->SetIsEnabled(false);
	SearchForSessions();

}

void UserverSelectionWidget::JoinButtonClicked()
{
	if (LastSelectedItem && SessionListView)
	{
		int32 ItemIndex = SessionListView->GetIndexForItem(LastSelectedItem);
		UDiggingGameInstance* GameInstance = Cast<UDiggingGameInstance>(GetGameInstance());
		//do name stuff here
		if (GameInstance)
		{
			GameInstance->JoinGame(ItemIndex);
		}
	}
}
void UserverSelectionWidget::HostButtonClicked()
{
	UDiggingGameInstance* GameInstance = Cast<UDiggingGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		if (HostButton)
		{
			JoinButton->SetIsEnabled(false);
			//if (NameTextBox)
			//{
			//	GameInstance->SetPlayerName(NameTextBox->GetText().ToString());
			//}
			GameInstance->HostGame();
		}
	}
}

void UserverSelectionWidget::OnItemClicked(UObject* ClickedItem)
{
	if (SessionListView == nullptr || ClickedItem == nullptr)
	{
		return;
	}

	if (LastSelectedItem)
	{
		if (UUSessionListItemUserWidget* LastWidget = Cast<UUSessionListItemUserWidget>(SessionListView->GetEntryWidgetFromItem(LastSelectedItem)))
		{
			LastWidget->SetItemSelected(false);
		}
	}
	if (UUSessionListItemUserWidget* SelectedWidget = Cast<UUSessionListItemUserWidget>(SessionListView->GetEntryWidgetFromItem(ClickedItem)))
	{
		SelectedWidget->SetItemSelected(true);
		LastSelectedItem = ClickedItem;
		JoinButton->SetIsEnabled(true);

	}
}


void UserverSelectionWidget::OnFindSessionsComplete(FString Str)
{
	USessionListItemData* NewSessionItem = NewObject<USessionListItemData>();
	if (NewSessionItem)
	{
		NewSessionItem->SessionName = Str;
	}

	if (SessionListView)
	{
		SessionListView->AddItem(NewSessionItem);
	}

	RefreshButton->SetIsEnabled(true);
}
