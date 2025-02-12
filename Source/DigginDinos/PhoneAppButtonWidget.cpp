// Fill out your copyright notice in the Description page of Project Settings.


#include "PhoneAppButtonWidget.h"
#include "PhoneApp.h"
#include "PhoneAppWidget.h"

void UPhoneAppButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

}

void UPhoneAppButtonWidget::OnClicked()
{
	parentApp->AppContents->ToggleState();
}

