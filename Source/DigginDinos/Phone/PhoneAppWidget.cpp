// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#include "PhoneAppWidget.h"

void UPhoneAppWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetState(EPhoneAppState::Inactive);
}

void UPhoneAppWidget::Init()
{
}

void UPhoneAppWidget::ToggleState()
{
	if (state == EPhoneAppState::Inactive) {
		SetState(EPhoneAppState::Active);
	}
	else {
		SetState(EPhoneAppState::Inactive);
	}
}

void UPhoneAppWidget::SetState(EPhoneAppState newState)
{
	//hides and reveals the app widget based on the new state
	if (newState != state) {
		state = newState;

		switch (state)
		{
		case EPhoneAppState::Unknown:
			break;
		case EPhoneAppState::Active:
			SetVisibility(ESlateVisibility::Visible);
			break;
		case EPhoneAppState::Inactive:
			SetVisibility(ESlateVisibility::Hidden);
			break;
		default:
			break;
		}
	}
}
