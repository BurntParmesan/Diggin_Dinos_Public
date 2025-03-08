// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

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
	//closes any open apps, and then opens the parent's app
	phone->CloseAllApps();
	parentApp->AppContents->ToggleState();
}

