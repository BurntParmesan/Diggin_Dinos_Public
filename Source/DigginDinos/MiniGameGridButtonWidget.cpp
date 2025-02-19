// Fill out your copyright notice in the Description page of Project Settings.


#include "MiniGameGridButtonWidget.h"
#include "MinigameWidget.h"
#include "Components/Button.h"

void UMiniGameGridButtonWidget::NativeConstruct()
{
	Button->OnClicked.AddDynamic(this, &UMiniGameGridButtonWidget::OnClicked);
	Button->OnHovered.AddDynamic(this, &UMiniGameGridButtonWidget::OnHovered);
	Button->OnUnhovered.AddDynamic(this, &UMiniGameGridButtonWidget::OnUnhovered);
	DefaultStyle = Button->GetStyle();
}

void UMiniGameGridButtonWidget::SetParentMiniGame(UMinigameWidget* game)
{
	ParentMiniGame = game;
}

void UMiniGameGridButtonWidget::OnClicked()
{
	ParentMiniGame->OnButtonPressed(this);
}

void UMiniGameGridButtonWidget::OnHovered()
{
	ParentMiniGame->OnButtonHovered(this);
}

void UMiniGameGridButtonWidget::OnUnhovered()
{
	ParentMiniGame->OnButtonUnhovered(this);
}
