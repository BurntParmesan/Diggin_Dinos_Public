// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-5-2025: digsites are now hidden until within interaction range -FT
//	3-3-2025: Added comment block at top -FT
//	2-4-2025: Initial creation - QS



#include "DigSite.h"
#include "Components/BoxComponent.h"
#include <Net/UnrealNetwork.h>

// Sets default values
ADigSite::ADigSite() :
	Type(EDigSiteType::Unknown),
	OverrideIsVisible(false),
	revealed(false)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Tags.Add("DigSite");

	bReplicates = true;
}

// Called when the game starts or when spawned
void ADigSite::BeginPlay()
{
	Super::BeginPlay();
	//hiding the mesh if override is false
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
	Server_ResetDigSite();
}

void ADigSite::Server_ResetDigSite_Implementation()
{
	//hides the digsite and resets its state
	SetVisibility(false);
	revealed = false;
}

void ADigSite::RevealDigSite()
{
	Server_RevealDigSite();
}

void ADigSite::Server_RevealDigSite_Implementation()
{
	if (!revealed) {
		SetVisibility(true);
		revealed = true;
	}
}


void ADigSite::SetVisibility(bool isVisible)
{
	//getting the mesh
	auto mesh = GetComponentByClass<UStaticMeshComponent>();
	if (mesh) {
		//setting the visiblilty, if overrideIsVisible is set, then it's always made visible
		if (OverrideIsVisible) {
			mesh->SetVisibility(true, true);
		}
		else {
			mesh->SetVisibility(isVisible, true);
		}
	}
}

void ADigSite::OnRep_SetVisibility()
{
	SetVisibility(revealed);
}

void ADigSite::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	// Call the Super
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Add properties to replicated for the derived class
	DOREPLIFETIME(ADigSite, revealed);
}

