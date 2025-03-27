// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "MainMenuContainerWidget.h"
#include "MainMenuWidget.h"
#include "ServerSelectionWidget.h"
#include "Components/WidgetSwitcher.h"
void UMainMenuContainerWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (WidgetSwitcher)
    {
        MainMenuWidget = CreateWidget<UMainMenuWidget>(GetWorld(), MainMenuWidgetTemplate);
        ServerSelectionWidget = CreateWidget<UServerSelectionWidget>(GetWorld(), ServerSelectionWidgetTemplate);

        if (MainMenuWidget && ServerSelectionWidget)
        {
            WidgetSwitcher->AddChild(MainMenuWidget);
            WidgetSwitcher->AddChild(ServerSelectionWidget);

            MainMenuWidget->SetParent(this);
            ServerSelectionWidget->SetParent(this);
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
}



