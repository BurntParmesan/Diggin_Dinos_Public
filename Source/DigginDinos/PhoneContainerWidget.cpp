// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#include "PhoneContainerWidget.h"
#include "PhoneWidget.h"
#include "Components/Button.h"
#include "Components/Overlay.h"

void UPhoneContainerWidget::NativeConstruct()
{
	Super::NativeConstruct();
	PhoneWidget->containerWidget = this;
	PhoneWidget->Init(this);
	PhoneToggleButton->OnClicked.AddDynamic(this, &UPhoneContainerWidget::ToggleState);
	SetFocus();
}

void UPhoneContainerWidget::ToggleState()
{
	PhoneWidget->ToggleState();
	if (PhoneWidget->GetVisibility() == ESlateVisibility::Visible) {
		CollapsedBoneMeterOverlay->SetVisibility(ESlateVisibility::Hidden);
		PhoneToggleButton->SetVisibility(ESlateVisibility::Hidden);
		SetKeyboardFocus();
	}
	else {
		CollapsedBoneMeterOverlay->SetVisibility(ESlateVisibility::Visible);
		PhoneToggleButton->SetVisibility(ESlateVisibility::Visible);
	}
}

