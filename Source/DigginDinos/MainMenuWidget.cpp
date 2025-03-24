// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "MainMenuWidget.h"
#include "MainMenuContainerWidget.h"
#include "Components/Button.h"
#include <Kismet/KismetSystemLibrary.h>
#include <Kismet/GameplayStatics.h>
void UMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (NewGameBtn)
	{
		NewGameBtn->OnClicked.AddDynamic(this, &UMainMenuWidget::NewButtonClicked);
	}
	if (LoadGameBtn)
	{
		LoadGameBtn->OnClicked.AddDynamic(this, &UMainMenuWidget::LoadButtonClicked);
	}
	if (QuitGameBtn)
	{
		QuitGameBtn->OnClicked.AddDynamic(this, &UMainMenuWidget::QuitButtonClicked);
	}
}

void UMainMenuWidget::SetParent(UMainMenuContainerWidget* InParentMenu)
{
	ParentMenu = InParentMenu;
}
void UMainMenuWidget::OnShow() 
{
	PlayAnimation(Slide, 0.0f, 1, EUMGSequencePlayMode::Forward);
}
void UMainMenuWidget::NewButtonClicked()
{
	ParentMenu->ShowServerSelector();
}

void UMainMenuWidget::LoadButtonClicked()
{
	ParentMenu->ShowServerSelector();
}

void UMainMenuWidget::QuitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), UGameplayStatics::GetPlayerController(GetWorld(), 0),EQuitPreference::Quit, true);
}
