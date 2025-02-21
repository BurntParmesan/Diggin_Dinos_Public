// Fill out your copyright notice in the Description page of Project Settings.


#include "PhoneAppButtonWidget.h"
#include "PhoneApp.h"
#include "PhoneAppWidget.h"
#include "PhoneWidget.h"

void UPhoneAppButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

}

void UPhoneAppButtonWidget::OnClicked()
{
	phone->CloseAllApps();
	parentApp->AppContents->ToggleState();
}

