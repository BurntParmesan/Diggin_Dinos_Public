// Fill out your copyright notice in the Description page of Project Settings.


#include "MiniGameGridButtonWidget.h"
#include "MinigameWidget.h"

void UMiniGameGridButtonWidget::NativeConstruct()
{
}

void UMiniGameGridButtonWidget::SetParentMiniGame(UMinigameWidget* game)
{
	ParentMiniGame = game;
}

void UMiniGameGridButtonWidget::OnClicked()
{
	ParentMiniGame->OnButtonPressed(this);
}
