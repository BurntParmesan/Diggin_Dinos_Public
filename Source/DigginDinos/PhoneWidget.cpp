// Fill out your copyright notice in the Description page of Project Settings.

#include "PhoneWidget.h"
#include "PhoneApp.h"
#include "Components/UniformGridPanel.h"
#include "Components/Overlay.h"
#include "PhoneAppButtonWidget.h"
#include "PhoneAppWidget.h"
#include "DinoCharacter.h"
#include "Components/Button.h"


void UPhoneWidget::NativeConstruct()
{
	Super::NativeConstruct();

	//Create an app button for each one defined within the blueprint
	for (int i = 0; i < AppTemplates.Num(); i++) {

			//creating the app
			UPhoneApp* app = NewObject<UPhoneApp>(this, AppTemplates[i]);
			Apps.Push(app);
			//creating the app button
			app->AppButton = CreateWidget<UPhoneAppButtonWidget>(this, app->AppButtonTemplate);
			app->AppButton->parentApp = app;
			app->AppButton->phone = this;
			//app->AppButton->OnClicked.AddDynamic(this, &UPhoneAppButtonWidget::LaunchApp);
			if (i > 1) {
				GridPanel->AddChildToUniformGrid(app->AppButton, 1, i-2);

			}
			else {
				GridPanel->AddChildToUniformGrid(app->AppButton, 0, i);
			}
			//creating the app content

			//TODO: SETUP CHARACTER REFRENCE TO GET DISTANCE FOR BONE METER
			//SETUP BUTTON TRIGGERING THE APP
			//SETUP UI
			//SETUP BONE APP
			app->AppContents = CreateWidget<UPhoneAppWidget>(this, app->AppContentsTemplate);
			app->AppContents->character = Cast<ADinoCharacter>(GetPlayerContext().GetPlayerController()->GetCharacter());
			app->AppContents->Init();
			AppCanvas->AddChildToOverlay(app->AppContents);

	}
	SetState(EPhoneState::Inactive);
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
			break;
		case EPhoneState::Inactive:
			SetVisibility(ESlateVisibility::Hidden);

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
