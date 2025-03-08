// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-4-2025: Initial creation - QS



#include "DigSite.h"
#include "Components/BoxComponent.h"

// Sets default values
ADigSite::ADigSite() :
	Type(EDigSiteType::Unknown),
	OverrideIsVisible(false),
	revealed(false)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Tags.Add("DigSite");
}

// Called when the game starts or when spawned
void ADigSite::BeginPlay()
{
	Super::BeginPlay();
	auto mesh = GetComponentByClass<UStaticMeshComponent>();
	if (mesh) {
		mesh->SetVisibility(OverrideIsVisible, true);
	}
	revealed = false;
}

// Called every frame
void ADigSite::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADigSite::SetDigSiteType(EDigSiteType type)
{
	Type = type;
}

EDigSiteType ADigSite::GetDigSiteType()
{
	return Type;
}

void ADigSite::ResetDigSite()
{
	SetVisibility(false);
	revealed = false;
}

void ADigSite::RevealDigSite()
{
	if (!revealed) {
		SetVisibility(true);
		revealed = true;
	}
}


void ADigSite::SetVisibility(bool isVisible)
{
	auto mesh = GetComponentByClass<UStaticMeshComponent>();
	if (mesh) {
		if (OverrideIsVisible) {
			mesh->SetVisibility(true, true);
		}
		else {
			mesh->SetVisibility(isVisible, true);
		}
	}
}

