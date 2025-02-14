// Fill out your copyright notice in the Description page of Project Settings.


#include "BoneMeterPhoneAppWidget.h"
#include "DinoCharacter.h"
#include "Components/Image.h"
#include "Kismet/KismetMathLibrary.h"
void UBoneMeterPhoneAppWidget::Init()
{
	//perform setup here
	SetVisibility(ESlateVisibility::Hidden);
	state = EPhoneAppState::Inactive;
}

void UBoneMeterPhoneAppWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	//max targeting distance, hardcoded for nowsies
	//Ask the group about that, what should be the max distance to find a dig site
	//the max is now the start position of the player when they press start
	float distPerc = character->DistanceToNearestSite / 5000.0f;

	//the angles are hardcoded rn, but once the real assets are in, they'll be reconfigured
	Needle->SetRenderTransformAngle(UKismetMathLibrary::Clamp( UKismetMathLibrary::Lerp(145.0f, -35.0f,distPerc), -35.0f, 145.0f));
}


//okay
//need to implement the start and stop buttons
//the start will replace the logic bound to e right now
//and it'll store the players location at the time of pressing it
//the stop button will just set it back to the start