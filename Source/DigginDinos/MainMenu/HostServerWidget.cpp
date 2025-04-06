// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "HostServerWidget.h"
#include "DiggingGameInstance.h"
#include "Components/Button.h"
#include "Components/ListView.h"
#include "Kismet/GameplayStatics.h"
#include "USessionListItemUserWidget.h"
#include "SessionListItemData.h"
#include "MainMenuContainerWidget.h"
#include "Components/EditableTextBox.h"

void UHostServerWidget::NativeConstruct()
{

	if (HostServerButton)
	{
		HostServerButton->OnClicked.AddDynamic(this, &UHostServerWidget::HostButtonClicked);
	}
	if (BackButton)
	{
		BackButton->OnClicked.AddDynamic(this, &UHostServerWidget::BackButtonClicked);
	}
}

void UHostServerWidget::HostButtonClicked()
{
	UDiggingGameInstance* GameInstance = Cast<UDiggingGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		if (HostServerButton)
		{
			GameInstance->HostGame(ServerNameTextBox->GetText().ToString());
		}
	}
}

void UHostServerWidget::SetParent(UMainMenuContainerWidget* InParentMenu)
{
	ParentMenu = InParentMenu;
}

void UHostServerWidget::BackButtonClicked()
{
	//go back to main menu
	ParentMenu->ShowMainMenu();
}