// Fill out your copyright notice in the Description page of Project Settings.


#include "ButtonUserWidget.h"
#include "Components/Button.h"
#include "MinigameWidget.h"

void UButtonUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Button->OnClicked.AddDynamic(this, &UButtonUserWidget::OnClicked);
}

void UButtonUserWidget::SetParentMiniGame(UMinigameWidget* game)
{
	ParentMinigame = game;
}

void UButtonUserWidget::OnClicked()
{
	ParentMinigame->OnButtonPressed(this);
}
