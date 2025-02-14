// Fill out your copyright notice in the Description page of Project Settings.


#include "BoneMeterPhoneAppWidget.h"
#include "DinoCharacter.h"
#include "Components/Image.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/Button.h"
#include "DiggingGameModeBase.h"
#include "DigSiteManager.h"
void UBoneMeterPhoneAppWidget::Init()
{
	//perform setup here
	SetVisibility(ESlateVisibility::Hidden);
	state = EPhoneAppState::Inactive;
	StartBtn->OnClicked.AddDynamic(this, &UBoneMeterPhoneAppWidget::OnStartClicked);
	StopBtn->OnClicked.AddDynamic(this, &UBoneMeterPhoneAppWidget::OnStopClicked);
	boneMeterState = EBoneMeterState::Inactive;
}

void UBoneMeterPhoneAppWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	if (boneMeterState == EBoneMeterState::Active && character->NearestDigSite != nullptr){

		float distPerc = character->DistanceToNearestSite / characterStartDistance;
		Needle->SetRenderTransformAngle(UKismetMathLibrary::Clamp(UKismetMathLibrary::Lerp(NeedleMaxAngle, NeedleMinAngle, distPerc), NeedleMinAngle, NeedleMaxAngle));
	}
}

void UBoneMeterPhoneAppWidget::OnStartClicked()
{
	if (boneMeterState == EBoneMeterState::Inactive) {
		boneMeterState = EBoneMeterState::Active;
		ADiggingGameModeBase* gamemode = Cast<ADiggingGameModeBase>(GetWorld()->GetAuthGameMode());
		character->NearestDigSite = gamemode->GetDigSiteManager()->GetNearestValidDigSiteToPlayer(character);
		characterStartDistance = character->GetDistanceTo(character->NearestDigSite);
	}
}

void UBoneMeterPhoneAppWidget::OnStopClicked()
{
	if (boneMeterState == EBoneMeterState::Active) {
		boneMeterState = EBoneMeterState::Inactive;
		characterStartDistance = 0.0f;
	}
}


//okay
//need to implement the start and stop buttons
//the start will replace the logic bound to e right now
//and it'll store the players location at the time of pressing it
//the stop button will just set it back to the start

//need to go back to stopped once the thing is digged up