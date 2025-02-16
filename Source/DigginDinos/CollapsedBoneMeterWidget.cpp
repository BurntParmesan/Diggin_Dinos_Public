// Fill out your copyright notice in the Description page of Project Settings.


#include "CollapsedBoneMeterWidget.h"
#include "Components/Image.h"
void UCollapsedBoneMeterWidget::SetNeedle(float angle)
{
	Needle->SetRenderTransformAngle(angle);
}
