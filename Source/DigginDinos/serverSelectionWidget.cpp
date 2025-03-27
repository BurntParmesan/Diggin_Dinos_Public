// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "serverSelectionWidget.h"
#include "DiggingGameInstance.h"
#include "Components/Button.h"
#include "Components/ListView.h"
#include "Kismet/GameplayStatics.h"
#include "USessionListItemUserWidget.h"
#include "SessionListItemData.h"
#include "MainMenuContainerWidget.h"
void UServerSelectionWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (HostButton)
	{
		HostButton->OnClicked.AddDynamic(this, &UServerSelectionWidget::HostButtonClicked);
	}
	if (JoinButton)
	{
		JoinButton->OnClicked.AddDynamic(this, &UServerSelectionWidget::JoinButtonClicked);
	}
	if (RefreshButton)
	{
		RefreshButton->OnClicked.AddDynamic(this, &UServerSelectionWidget::RefreshButtonClicked);
	}
	if (SessionListView)
	{
		SessionListView->OnItemClicked().AddUObject(this, &UServerSelectionWidget::OnItemClicked);
	}
	if (BackButton)
	{
		BackButton->OnClicked.AddDynamic(this, &UServerSelectionWidget::BackButtonClicked);
	}
}

void UServerSelectionWidget::SearchForSessions()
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

void UServerSelectionWidget::BackButtonClicked()
{
	//go back to main menu
	ParentMenu->ShowMainMenu();
}

void UServerSelectionWidget::RefreshButtonClicked()
{
	JoinButton->SetIsEnabled(false);
	RefreshButton->SetIsEnabled(false);
	SearchForSessions();

}

void UServerSelectionWidget::JoinButtonClicked()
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
void UServerSelectionWidget::HostButtonClicked()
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

void UServerSelectionWidget::OnItemClicked(UObject* ClickedItem)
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


void UServerSelectionWidget::OnFindSessionsComplete(FString Str, int32 Pc, int32 Mc)
{
	USessionListItemData* NewSessionItem = NewObject<USessionListItemData>();
	if (NewSessionItem)
	{
		NewSessionItem->SessionName = Str;
		NewSessionItem->PlayerCount = Pc;
		NewSessionItem->MaxPlayers = Mc;
	}

	if (SessionListView)
	{
		SessionListView->AddItem(NewSessionItem);
	}

	RefreshButton->SetIsEnabled(true);
}

void UServerSelectionWidget::SetParent(UMainMenuContainerWidget* InParentMenu)
{
	ParentMenu = InParentMenu;
}
