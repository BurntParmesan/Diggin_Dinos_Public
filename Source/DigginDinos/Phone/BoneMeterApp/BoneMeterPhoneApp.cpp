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

void UBoneMeterPhoneApp::Init()
{
	boneMeterState = EBoneMeterState::Inactive;
	character->boneMeterApp = this;
	collapsedMeter = CreateWidget<UCollapsedBoneMeterWidget>(phone->containerWidget, collapsedMeterTemplate);
	collapsedMeter->SetVisibility(ESlateVisibility::Hidden);
	phone->containerWidget->CollapsedBoneMeterOverlay->AddChildToOverlay(collapsedMeter);

}

void UBoneMeterPhoneApp::OnStart()
{
	if (boneMeterState != EBoneMeterState::Active) {
		boneMeterState = EBoneMeterState::Active;
		//getting the nearest digsite
		ADiggingGameModeBase* gamemode = Cast<ADiggingGameModeBase>(character->GetWorld()->GetAuthGameMode());
			NearestDigSite = gamemode->GetDigSiteManager()->GetNearestValidDigSiteToPlayer(character);
			//calculating the distance to that digsite
			characterStartDistance = character->GetDistanceTo(NearestDigSite);
			//making the collapsed meter visible
			collapsedMeter->SetVisibility(ESlateVisibility::Visible);
			
	}
}

void UBoneMeterPhoneApp::OnStop()
{
	if (boneMeterState != EBoneMeterState::Inactive) {
		boneMeterState = EBoneMeterState::Inactive;
		//clearing tracked digsite and related values
		NearestDigSite = nullptr;
		characterStartDistance = 0.0f;
		//resetting the ui
		UBoneMeterPhoneAppWidget* contents = Cast<UBoneMeterPhoneAppWidget>(AppContents);
		contents->SetNeedle(NeedleMinAngle);
		//hiding collapsed meter
		collapsedMeter->SetVisibility(ESlateVisibility::Hidden);

	}
}

void UBoneMeterPhoneApp::Tick(float delta)
{
	//if the meter is active and there is a digsite to track
	if (boneMeterState == EBoneMeterState::Active && NearestDigSite != nullptr) {
		//tracking the location of the digsite based on the players distance
		//the location used for the player is moved to the ground, since the digsites are in the ground.
		FVector characterFootPosition = character->GetActorLocation();
		characterFootPosition.Z -= character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		DistanceToNearestSite = FVector::Distance(characterFootPosition,NearestDigSite->GetActorLocation());
		//if the player is within the interact distance, reveal the digsite
		if (DistanceToNearestSite <= GameConstants::DigSiteInteractDistance && !NearestDigSite->revealed) {
			NearestDigSite->RevealDigSite();
		}
		//update the needle on both meters
		float distPerc = DistanceToNearestSite / characterStartDistance;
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