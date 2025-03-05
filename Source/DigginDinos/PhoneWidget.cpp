// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#include "PhoneWidget.h"
#include "PhoneApp.h"
#include "Components/UniformGridPanel.h"
#include "Components/Overlay.h"
#include "PhoneAppButtonWidget.h"
#include "PhoneAppWidget.h"
#include "DinoCharacter.h"
#include "Components/Button.h"
#include <Blueprint/WidgetBlueprintLibrary.h>


void UPhoneWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UPhoneWidget::SetState(EPhoneState newState)
{
	if (newState != state) {
		state = newState;

		switch (state)
		{
		case EPhoneState::Unknown:
			break;
		case EPhoneState::Active:
			SetVisibility(ESlateVisibility::Visible);
			if (Apps.Num() > 0) {
				if(Apps[0] != NULL)
				Apps[0]->AppButton->SetFocus();
				Apps[0]->AppButton->SetKeyboardFocus();
			}
			//SetKeyboardFocus();
			break;
		case EPhoneState::Inactive:
			SetVisibility(ESlateVisibility::Hidden);
			UWidgetBlueprintLibrary::SetFocusToGameViewport();

			break;
		default:
			break;
		}
	}

}

void UPhoneWidget::ToggleState() {
	if (state == EPhoneState::Inactive) {
		SetState(EPhoneState::Active);
	}
	else {
		SetState(EPhoneState::Inactive);
	}
}

void UPhoneWidget::CloseAllApps() {
	for (UPhoneApp* app : Apps) {
		app->AppContents->SetState(EPhoneAppState::Inactive);
	}
}

void UPhoneWidget::Init(UPhoneContainerWidget* container)
{
	//Create an app button for each one defined within the blueprint
	for (int i = 0; i < AppTemplates.Num(); i++) {

		//creating the app
		auto app = NewObject<UPhoneApp>(this, AppTemplates[i]);
		app->phone = this;
		app->character = Cast<ADinoCharacter>(GetPlayerContext().GetPlayerController()->GetCharacter());
		Apps.Push(app);
		//creating the app button
		app->AppButton = CreateWidget<UPhoneAppButtonWidget>(this, app->AppButtonTemplate);
		app->AppButton->parentApp = app;
		app->AppButton->phone = this;
		//app->AppButton->OnClicked.AddDynamic(this, &UPhoneAppButtonWidget::LaunchApp);
		if (i > 1) {
			GridPanel->AddChildToUniformGrid(app->AppButton, 1, i - 2);
		}
		else {
			GridPanel->AddChildToUniformGrid(app->AppButton, 0, i);
		}
		app->AppContents = CreateWidget<UPhoneAppWidget>(this, app->AppContentsTemplate);
		app->AppContents->parentApp = app;
		app->Init();
		app->AppContents->Init();
		AppCanvas->AddChildToOverlay(app->AppContents);

	}
	SetState(EPhoneState::Inactive);
}
