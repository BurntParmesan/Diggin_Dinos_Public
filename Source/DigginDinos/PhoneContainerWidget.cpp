#include "PhoneContainerWidget.h"
#include "PhoneWidget.h"
#include "Components/Button.h"
#include "Components/Overlay.h"
//#include "Framework/Application/NavigationConfig.h"

void UPhoneContainerWidget::NativeConstruct()
{
	Super::NativeConstruct();
	PhoneWidget->containerWidget = this;
	PhoneWidget->Init(this);
	PhoneToggleButton->OnClicked.AddDynamic(this, &UPhoneContainerWidget::ToggleState);
	SetFocus();

	//auto NavConfig = FSlateApplication::Get().GetNavigationConfig();
	//NavConfig->KeyEventRules.Remove(EKeys::Gamepad_LeftStick_Down);
	//NavConfig->KeyEventRules.Remove(EKeys::Gamepad_LeftStick_Up);
	//NavConfig->KeyEventRules.Remove(EKeys::Gamepad_LeftStick_Left);
	//NavConfig->KeyEventRules.Remove(EKeys::Gamepad_LeftStick_Right);
}

void UPhoneContainerWidget::ToggleState()
{
	PhoneWidget->ToggleState();
	if (PhoneWidget->GetVisibility() == ESlateVisibility::Visible) {
		CollapsedBoneMeterOverlay->SetVisibility(ESlateVisibility::Hidden);
		PhoneToggleButton->SetVisibility(ESlateVisibility::Hidden);
		SetKeyboardFocus();
	}
	else {
		CollapsedBoneMeterOverlay->SetVisibility(ESlateVisibility::Visible);
		PhoneToggleButton->SetVisibility(ESlateVisibility::Visible);
	}
}

