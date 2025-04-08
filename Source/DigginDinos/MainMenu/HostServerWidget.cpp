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
		HostGameDelegate.BindDynamic(this, &UHostServerWidget::HostServer);
		HostServerButton->OnClicked.AddDynamic(this, &UHostServerWidget::HostButtonClicked);
	}
	if (BackButton)
	{
		BackButton->OnClicked.AddDynamic(this, &UHostServerWidget::BackButtonClicked);
	}
}

void UHostServerWidget::OnShow()
{
	PlayAnimation(Slide, 0.0f, 1, EUMGSequencePlayMode::Forward);
}

void UHostServerWidget::HostButtonClicked()
{
	BindToAnimationFinished(SlideOut, HostGameDelegate);
	PlayAnimation(SlideOut, 0.0f, 1, EUMGSequencePlayMode::Forward);
}

void UHostServerWidget::SetParent(UMainMenuContainerWidget* InParentMenu)
{
	ParentMenu = InParentMenu;
	BackButtonDelegate.BindDynamic(ParentMenu, &UMainMenuContainerWidget::ShowMainMenu);
}

void UHostServerWidget::BackButtonClicked()
{
	BindToAnimationFinished(SlideOut, BackButtonDelegate);
	PlayAnimation(SlideOut, 0.0f, 1, EUMGSequencePlayMode::Forward);

}

void UHostServerWidget::HostServer()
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
