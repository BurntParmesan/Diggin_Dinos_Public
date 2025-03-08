// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-15-2025: Initial creation - FT

#include "BoneMeterPhoneAppWidget.h"
#include "DinoCharacter.h"
#include "Components/Image.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/Button.h"
#include "DiggingGameModeBase.h"
#include "DigSiteManager.h"
#include "Components/TextBlock.h"
#include "BoneMeterPhoneApp.h"

void UBoneMeterPhoneAppWidget::Init()
{
	SetVisibility(ESlateVisibility::Hidden);
	state = EPhoneAppState::Inactive;
	StartBtn->OnClicked.AddDynamic(this, &UBoneMeterPhoneAppWidget::OnStart);
	StopBtn->OnClicked.AddDynamic(this, &UBoneMeterPhoneAppWidget::OnStop);
	StatusText->SetText(stoppedStatusText);
}

void UBoneMeterPhoneAppWidget::OnStart()
{
	//starting the bone meter app when the button is pressed
	UBoneMeterPhoneApp* parent = static_cast<UBoneMeterPhoneApp*>(parentApp);
	parent->OnStart();
	StatusText->SetText(runningStatusText);
}

void UBoneMeterPhoneAppWidget::OnStop()
{
	//stopping the bone meter app when the button is pressed
	UBoneMeterPhoneApp* parent = static_cast<UBoneMeterPhoneApp*>(parentApp);
	parent->OnStop();
	StatusText->SetText(stoppedStatusText);
}

void UBoneMeterPhoneAppWidget::SetNeedle(float angle)
{
	Needle->SetRenderTransformAngle(angle);
}
