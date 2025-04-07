// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added gamepad support -FT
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
#include "Engine/GameInstance.h"

void UPhoneWidget::SetState(EPhoneState newState)
{
	//toggles visiblilty based on new state
	if (newState != state) {
		state = newState;
		bool appOpen = false;

		switch (state)
		{
		case EPhoneState::Unknown:
			break;
		case EPhoneState::Active:
			SetVisibility(ESlateVisibility::Visible);
			//if there are any apps, set the first apps button to be focused.
			//this is done to let gamepad users navigate the phone's ui
			if (Apps.Num() > 0) {
				if (Apps[0] != NULL) {
					Apps[0]->AppButton->SetFocus();
					Apps[0]->AppButton->SetKeyboardFocus();
				}
			}

			//open first app if nothing is open
			for (UPhoneApp* app : Apps) {
				if (app->AppContents->GetState() ==EPhoneAppState::Active) {
					appOpen = true;
				}
			}
			if (!appOpen) {
				if (Apps[0] != NULL) {
					Apps[0]->AppContents->SetState(EPhoneAppState::Active);
				}
			}
			SetKeyboardFocus();
			break;
		case EPhoneState::Inactive:
			SetVisibility(ESlateVisibility::Hidden);
			//returns gamepad focus to the main game screen, so they can't control the phone while it's closed
			//UWidgetBlueprintLibrary::SetFocusToGameViewport();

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

void UPhoneWidget::Init()
{
	//Create an app button for each one defined within the blueprint
	for (int i = 0; i < AppTemplates.Num(); i++) {

		//creating the app
		auto app = NewObject<UPhoneApp>(this, AppTemplates[i]);
		app->phone = this;
		app->character = Cast<ADinoCharacter>(GetGameInstance()->GetFirstLocalPlayerController()->GetCharacter());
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
