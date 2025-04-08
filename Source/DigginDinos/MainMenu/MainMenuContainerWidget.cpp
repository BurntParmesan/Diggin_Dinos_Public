// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "MainMenuContainerWidget.h"
#include "MainMenuWidget.h"
#include "ServerSelectionWidget.h"
#include "HostServerWidget.h"
#include "Components/WidgetSwitcher.h"
void UMainMenuContainerWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (WidgetSwitcher)
    {
        MainMenuWidget = CreateWidget<UMainMenuWidget>(GetWorld(), MainMenuWidgetTemplate);
        ServerSelectionWidget = CreateWidget<UServerSelectionWidget>(GetWorld(), ServerSelectionWidgetTemplate);
        HostServerWidget = CreateWidget<UHostServerWidget>(GetWorld(), HostServerWidgetTemplate);

        if (MainMenuWidget && ServerSelectionWidget && HostServerWidget)
        {
            WidgetSwitcher->AddChild(MainMenuWidget);
            WidgetSwitcher->AddChild(ServerSelectionWidget);
            WidgetSwitcher->AddChild(HostServerWidget);

            MainMenuWidget->SetParent(this);
            ServerSelectionWidget->SetParent(this);
            HostServerWidget->SetParent(this);
            ShowMainMenu();
        }
    }
}

void UMainMenuContainerWidget::ShowMainMenu()
{
    MainMenuWidget->OnShow();
    WidgetSwitcher->SetActiveWidget(MainMenuWidget);
}

void UMainMenuContainerWidget::ShowServerSelector()
{
    WidgetSwitcher->SetActiveWidget(ServerSelectionWidget);
    ServerSelectionWidget->OnShow();

}

void UMainMenuContainerWidget::ShowHostServer()
{
    HostServerWidget->OnShow();
    WidgetSwitcher->SetActiveWidget(HostServerWidget);

}



