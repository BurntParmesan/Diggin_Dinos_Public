#include "PhoneContainerWidget.h"
#include "PhoneWidget.h"
#include "Components/Button.h"
#include "Components/Overlay.h"

void UPhoneContainerWidget::NativeConstruct()
{
	Super::NativeConstruct();
	PhoneWidget->containerWidget = this;
	PhoneWidget->Init(this);
	PhoneToggleButton->OnClicked.AddDynamic(this, &UPhoneContainerWidget::ToggleState);
}

void UPhoneContainerWidget::ToggleState()
{
	PhoneWidget->ToggleState();
	if (PhoneWidget->GetVisibility() == ESlateVisibility::Visible) {
		CollapsedBoneMeterOverlay->SetVisibility(ESlateVisibility::Hidden);
		PhoneToggleButton->SetVisibility(ESlateVisibility::Hidden);
	}
	else {
		CollapsedBoneMeterOverlay->SetVisibility(ESlateVisibility::Visible);
		PhoneToggleButton->SetVisibility(ESlateVisibility::Visible);
	}
}

