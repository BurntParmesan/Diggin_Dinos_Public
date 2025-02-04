// Fill out your copyright notice in the Description page of Project Settings.


#include "DigSite.h"
#include "Components/BoxComponent.h"

// Sets default values
ADigSite::ADigSite() :
	Type(EDigSiteType::Unknown)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Tags.Add("DigSite");
}

// Called when the game starts or when spawned
void ADigSite::BeginPlay()
{
	Super::BeginPlay();
	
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

