// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Chris Schwarz
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - CS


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