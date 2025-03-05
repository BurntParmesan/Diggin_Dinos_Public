// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterCustomize.h"
#include "Components/Button.h"
#include "ButtonUserWidget.h"

void UCharacterCustomize::NativeConstruct()
{
    Super::NativeConstruct();

    //create buttons
    /*RedButton = CreateWidget<UButtonUserWidget>(this, ColourButtonWidget);
    GreenButton = CreateWidget<UButtonUserWidget>(this, ColourButtonWidget);
    BlueButton = CreateWidget<UButtonUserWidget>(this, ColourButtonWidget);

    RedButton->SetPositionInViewport(FVector2D(200.0f, 200.0f));
    GreenButton->SetPositionInViewport(FVector2D(200.0f, 500.0f));
    BlueButton->SetPositionInViewport(FVector2D(200.0f, 800.0f));*/

    
}

void UCharacterCustomize::OnButtonClicked(UButtonUserWidget* pressedButton)
{

}
