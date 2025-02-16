// Fill out your copyright notice in the Description page of Project Settings.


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
	//perform setup here
	SetVisibility(ESlateVisibility::Hidden);
	state = EPhoneAppState::Inactive;
	StartBtn->OnClicked.AddDynamic(this, &UBoneMeterPhoneAppWidget::OnStart);
	StopBtn->OnClicked.AddDynamic(this, &UBoneMeterPhoneAppWidget::OnStop);
	StatusText->SetText(stoppedStatusText);
}

void UBoneMeterPhoneAppWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{

}

void UBoneMeterPhoneAppWidget::OnStart()
{
	UBoneMeterPhoneApp* parent = static_cast<UBoneMeterPhoneApp*>(parentApp);
	parent->OnStart();
	StatusText->SetText(runningStatusText);
}

void UBoneMeterPhoneAppWidget::OnStop()
{
	UBoneMeterPhoneApp* parent = static_cast<UBoneMeterPhoneApp*>(parentApp);
	parent->OnStop();
	StatusText->SetText(stoppedStatusText);
}

void UBoneMeterPhoneAppWidget::SetNeedle(float angle)
{
	Needle->SetRenderTransformAngle(angle);
}
