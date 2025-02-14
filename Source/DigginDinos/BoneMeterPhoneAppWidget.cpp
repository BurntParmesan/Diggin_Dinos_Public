// Fill out your copyright notice in the Description page of Project Settings.


#include "BoneMeterPhoneAppWidget.h"
#include "DinoCharacter.h"
#include "Components/Image.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/Button.h"
#include "DiggingGameModeBase.h"
#include "DigSiteManager.h"
#include "Components/TextBlock.h"

void UBoneMeterPhoneAppWidget::Init()
{
	//perform setup here
	SetVisibility(ESlateVisibility::Hidden);
	state = EPhoneAppState::Inactive;
	StartBtn->OnClicked.AddDynamic(this, &UBoneMeterPhoneAppWidget::OnStart);
	StopBtn->OnClicked.AddDynamic(this, &UBoneMeterPhoneAppWidget::OnStop);
	boneMeterState = EBoneMeterState::Inactive;
	StatusText->SetText(stoppedStatusText);
	character->boneMeterApp = this;
}

void UBoneMeterPhoneAppWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	if (boneMeterState == EBoneMeterState::Active && character->NearestDigSite != nullptr){

		float distPerc = character->DistanceToNearestSite / characterStartDistance;
		Needle->SetRenderTransformAngle(UKismetMathLibrary::Clamp(UKismetMathLibrary::Lerp(NeedleMaxAngle, NeedleMinAngle, distPerc), NeedleMinAngle, NeedleMaxAngle));
	}
}

void UBoneMeterPhoneAppWidget::OnStart()
{
	if (boneMeterState == EBoneMeterState::Inactive) {
		boneMeterState = EBoneMeterState::Active;
		ADiggingGameModeBase* gamemode = Cast<ADiggingGameModeBase>(GetWorld()->GetAuthGameMode());
		character->NearestDigSite = gamemode->GetDigSiteManager()->GetNearestValidDigSiteToPlayer(character);
		characterStartDistance = character->GetDistanceTo(character->NearestDigSite);
		StatusText->SetText(runningStatusText);
	}
}

void UBoneMeterPhoneAppWidget::OnStop()
{
	if (boneMeterState == EBoneMeterState::Active) {
		boneMeterState = EBoneMeterState::Inactive;
		characterStartDistance = 0.0f;
		StatusText->SetText(stoppedStatusText);

	}
}