// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "NameplateWidget.h"
#include "Components/TextBlock.h"

void UNameplateWidget::Init()
{
}

void UNameplateWidget::SetNameText(FText newName)
{
	PlayerNameTextBox->SetText(newName);
}
