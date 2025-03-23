// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added gamepad support -FT
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#include "PhoneContainerWidget.h"
#include "PhoneWidget.h"
#include "Components/Button.h"
#include "Components/Overlay.h"

void UPhoneContainerWidget::NativeConstruct()
{
	//setting up the phone widget
	Super::NativeConstruct();
	PhoneWidget->containerWidget = this;
	PhoneWidget->Init();
	PhoneToggleButton->OnClicked.AddDynamic(this, &UPhoneContainerWidget::ToggleState);
	SetFocus();
}

void UPhoneContainerWidget::ToggleState()
{
	//hiding and revealing the phone, bone meter, and the phone toggle button, based on the phone's state
	PhoneWidget->ToggleState();
	if (PhoneWidget->GetVisibility() == ESlateVisibility::Visible) {
		CollapsedBoneMeterOverlay->SetVisibility(ESlateVisibility::Hidden);
		PhoneToggleButton->SetVisibility(ESlateVisibility::Hidden);
		//SetKeyboardFocus();
	}
	else {
		CollapsedBoneMeterOverlay->SetVisibility(ESlateVisibility::Visible);
		PhoneToggleButton->SetVisibility(ESlateVisibility::Visible);
	}
}

