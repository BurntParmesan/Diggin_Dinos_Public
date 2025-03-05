// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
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
UBoneMeterPhoneApp::UBoneMeterPhoneApp()
{
}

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
		ADiggingGameModeBase* gamemode = Cast<ADiggingGameModeBase>(character->GetWorld()->GetAuthGameMode());
			NearestDigSite = gamemode->GetDigSiteManager()->GetNearestValidDigSiteToPlayer(character);
			characterStartDistance = character->GetDistanceTo(NearestDigSite);
			collapsedMeter->SetVisibility(ESlateVisibility::Visible);
			boneMeterState = EBoneMeterState::Active;
	}
}

void UBoneMeterPhoneApp::OnStop()
{
	if (boneMeterState != EBoneMeterState::Inactive) {
		boneMeterState = EBoneMeterState::Inactive;
		NearestDigSite = nullptr;
		characterStartDistance = 0.0f;
		UBoneMeterPhoneAppWidget* contents = Cast<UBoneMeterPhoneAppWidget>(AppContents);
		contents->SetNeedle(NeedleMinAngle);
		collapsedMeter->SetVisibility(ESlateVisibility::Hidden);

	}
}

//no longer used, can probably delete
void UBoneMeterPhoneApp::Restart()
{
	ADiggingGameModeBase* gamemode = Cast<ADiggingGameModeBase>(character->GetWorld()->GetAuthGameMode());
	NearestDigSite = gamemode->GetDigSiteManager()->GetNearestValidDigSiteToPlayer(character);
	characterStartDistance = character->GetDistanceTo(NearestDigSite);
	collapsedMeter->SetVisibility(ESlateVisibility::Visible);
	boneMeterState = EBoneMeterState::Active;
}

void UBoneMeterPhoneApp::Tick(float delta)
{
	if (boneMeterState == EBoneMeterState::Active && NearestDigSite != nullptr) {
		FVector characterFootPosition = character->GetActorLocation();
		characterFootPosition.Z -= character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		DistanceToNearestSite = FVector::Distance(characterFootPosition,NearestDigSite->GetActorLocation());
		if (DistanceToNearestSite <= GameConstants::DigSiteInteractDistance && !NearestDigSite->revealed) {
			NearestDigSite->RevealDigSite();
		}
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