// Fill out your copyright notice in the Description page of Project Settings.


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
