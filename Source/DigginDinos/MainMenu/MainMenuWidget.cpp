// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "MainMenuWidget.h"
#include "MainMenuContainerWidget.h"
#include "Components/Button.h"
#include <Kismet/KismetSystemLibrary.h>
#include "Animation/WidgetAnimation.h"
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
	HostGameDelegate.BindDynamic(ParentMenu, &UMainMenuContainerWidget::ShowHostServer);
	JoinGameDelegate.BindDynamic(ParentMenu, &UMainMenuContainerWidget::ShowServerSelector);

}
void UMainMenuWidget::OnShow() 
{
	PlayAnimation(Slide, 0.0f, 1, EUMGSequencePlayMode::Forward);
}

void UMainMenuWidget::NewButtonClicked()
{
	UnbindFromAnimationFinished(SlideOut,JoinGameDelegate);
	BindToAnimationFinished(SlideOut, HostGameDelegate);
	PlayAnimation(SlideOut, 0.0f, 1, EUMGSequencePlayMode::Forward);
}

void UMainMenuWidget::LoadButtonClicked()
{
	UnbindFromAnimationFinished(SlideOut, HostGameDelegate);
	BindToAnimationFinished(SlideOut, JoinGameDelegate);
	PlayAnimation(SlideOut, 0.0f, 1, EUMGSequencePlayMode::Forward);
}

void UMainMenuWidget::QuitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), UGameplayStatics::GetPlayerController(GetWorld(), 0),EQuitPreference::Quit, true);
}
