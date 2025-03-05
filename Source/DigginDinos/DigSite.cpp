// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - QS



#include "DigSite.h"
#include "Components/BoxComponent.h"

// Sets default values
ADigSite::ADigSite() :
	Type(EDigSiteType::Unknown),
	IsVisible(false)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Tags.Add("DigSite");
}

// Called when the game starts or when spawned
void ADigSite::BeginPlay()
{
	Super::BeginPlay();
	if (!IsVisible) {
		auto mesh = GetComponentByClass<UStaticMeshComponent>();
		if (mesh) {
			mesh->SetVisibility(false, true);
		}
	}
	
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

