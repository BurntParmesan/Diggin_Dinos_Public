// Fill out your copyright notice in the Description page of Project Settings.


#include "CharCustomWidget.h"
#include "Components/Button.h"
#include "CharCustomButtonWidget.h"
#include "GameConstants.h"

void UCharCustomWidget::NativeConstruct()
{
	Super::NativeConstruct();

	
}

void UCharCustomWidget::OnButtonPressed(UButtonUserWidget* pressedButton)
{
	button = CreateWidget<UCharCustomButtonWidget>(this, ButtonWidgetTemplate);
	button->SetPositionInViewport(FVector2D(990.0f, 540.0f));
	button->SetColorAndOpacity(FLinearColor::Blue);
}