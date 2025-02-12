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
	float distPerc = character->DistanceToNearestSite / 5000.0f;

	//the angles are hardcoded rn, but once the real assets are in, they'll be reconfigured
	Needle->SetRenderTransformAngle(UKismetMathLibrary::Clamp( UKismetMathLibrary::Lerp(130.0f, -50.0f,distPerc), -50.0f, 130.0f));
}
