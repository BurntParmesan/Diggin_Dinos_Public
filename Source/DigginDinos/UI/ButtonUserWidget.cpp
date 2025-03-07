// Fill out your copyright notice in the Description page of Project Settings.


#include "ButtonUserWidget.h"
#include "Components/Button.h"

void UButtonUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Button->OnClicked.AddDynamic(this, &UButtonUserWidget::OnClicked);
	Button->OnHovered.AddDynamic(this, &UButtonUserWidget::OnHovered);
	Button->OnUnhovered.AddDynamic(this, &UButtonUserWidget::OnUnhovered);
}

void UButtonUserWidget::OnClicked()
{
}

void UButtonUserWidget::OnHovered()
{
}

void UButtonUserWidget::OnUnhovered()
{
}
