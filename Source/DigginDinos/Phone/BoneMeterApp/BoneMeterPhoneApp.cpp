// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-7-2025: Added function comments -FT
//	3-5-2025: changed distance calculation to track from the players feet -FT
//	3-5-2025: Digsites are now hidden until the player gets within interaction range -FT
//	3-5-2025: Fixed bug where state was not retained -FT
//	3-3-2025: Added comment block at top -FT
//	2-15-2025: Initial creation - FT

#include "BoneMeterPhoneApp.h"
#include "DinoCharacter.h"
#include "Kismet/KismetMathLibrary.h"
#include "BoneMeterPhoneAppWidget.h"
#include "DiggingGameModeBase.h"
#include "DigSiteManager.h"
#include "CollapsedBoneMeterWidget.h"
#include "PhoneWidget.h"
#include "Components/Overlay.h"
#include "PhoneContainerWidget.h"
#include "GameConstants.h"
#include "Components/CapsuleComponent.h"
#include <DinoCharacterState.h>
#include "TutorialManager.h"

void UBoneMeterPhoneApp::Init()
{
	boneMeterState = EBoneMeterState::Inactive;
	character->boneMeterApp = this;
	collapsedMeter = CreateWidget<UCollapsedBoneMeterWidget>(phone->containerWidget, collapsedMeterTemplate);
	collapsedMeter->SetVisibility(ESlateVisibility::Hidden);
	phone->containerWidget->CollapsedBoneMeterOverlay->AddChildToOverlay(collapsedMeter);

}

void UBoneMeterPhoneApp::OnStart_Implementation()
{
	if (boneMeterState != EBoneMeterState::Active) {
		boneMeterState = EBoneMeterState::Active;
		//telling the character to track a new digsite
		character->TrackNearestDigsite();
			//calculating the distance to that digsite
			characterStartPosition = character->GetActorLocation();
			characterStartPosition.Z -= character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
			//making the collapsed meter visible
			collapsedMeter->SetVisibility(ESlateVisibility::Visible);

		if(character->GetPlayerState<ADinoCharacterState>()->TutorialManager)
		{
			character->GetPlayerState<ADinoCharacterState>()->TutorialManager->SetTutorialStage(ETutorialStage::FindSite);
		}
	}
}

void UBoneMeterPhoneApp::OnStop_Implementation()
{
	if (boneMeterState != EBoneMeterState::Inactive) {
		boneMeterState = EBoneMeterState::Inactive;
		//clearing tracked digsite and related values
		//NearestDigSite = nullptr;
		character->ClearTrackedDigsite();
		characterStartPosition = FVector::Zero();
		//resetting the ui
		UBoneMeterPhoneAppWidget* contents = Cast<UBoneMeterPhoneAppWidget>(AppContents);
		contents->SetNeedle(NeedleMinAngle);
		//hiding collapsed meter
		collapsedMeter->SetVisibility(ESlateVisibility::Hidden);

	}
}

ADigSite* UBoneMeterPhoneApp::GetTrackedDigSite()
{
	return character->GetPlayerState<ADinoCharacterState>()->TrackedDigSite;
}

void UBoneMeterPhoneApp::Tick(float delta)
{
	//if the meter is active and there is a digsite to track
	if (boneMeterState == EBoneMeterState::Active && GetTrackedDigSite() != nullptr) {
		//tracking the location of the digsite based on the players distance
		//the location used for the player is moved to the ground, since the digsites are in the ground.
		FVector characterFootPosition = character->GetActorLocation();
		characterFootPosition.Z -= character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		DistanceToNearestSite = FVector::Distance(characterFootPosition, GetTrackedDigSite()->GetActorLocation());
		//if the player is within the interact distance, reveal the digsite
		if (DistanceToNearestSite <= GameConstants::DigSiteInteractDistance && !GetTrackedDigSite()->revealed) {
			character->RevealTrackedDigsite();

			if (character->GetPlayerState<ADinoCharacterState>()->TutorialManager)
			{
				character->GetPlayerState<ADinoCharacterState>()->TutorialManager->SetTutorialStage(ETutorialStage::OpenSite);
			}
		}
		//update the needle on both meters
		float distPerc = DistanceToNearestSite / FVector::Distance(characterStartPosition, GetTrackedDigSite()->GetActorLocation());
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("distance to site: %f characterstart %f DISTPERC %f"), DistanceToNearestSite, characterStartPosition, distPerc));

		float needleAngle = UKismetMathLibrary::Clamp(UKismetMathLibrary::Lerp(NeedleMaxAngle, NeedleMinAngle, distPerc), NeedleMinAngle, NeedleMaxAngle);
		UBoneMeterPhoneAppWidget* contents = Cast<UBoneMeterPhoneAppWidget>(AppContents);
		contents->SetNeedle(needleAngle);
		collapsedMeter->SetNeedle(needleAngle);
	}
}

bool UBoneMeterPhoneApp::IsTickable() const
{
	return true;
}


TStatId UBoneMeterPhoneApp::GetStatId() const
{
	return TStatId();
}