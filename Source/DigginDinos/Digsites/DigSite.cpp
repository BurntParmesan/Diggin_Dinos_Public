// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-5-2025: digsites are now hidden until within interaction range -FT
//	3-3-2025: Added comment block at top -FT
//	2-4-2025: Initial creation - QS



#include "DigSite.h"
#include "Minigame.h"
#include "Components/BoxComponent.h"
#include <Net/UnrealNetwork.h>
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/AudioComponent.h"
#include <DiggingGameStateBase.h>


// Sets default values
ADigSite::ADigSite() :
	Type(EDigSiteType::Unknown),
	OverrideIsVisible(false),
	revealed(false)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>("Base Mesh");
	RootComponent = BaseMesh;

	particleEmitter = CreateDefaultSubobject<UNiagaraComponent>("Particle Emitter");
	particleEmitter->SetupAttachment(RootComponent);

	RevealedMesh = CreateDefaultSubobject<UStaticMeshComponent>("Revealed Mesh");
	RevealedMesh->SetupAttachment(RootComponent);

	AudioComp = CreateDefaultSubobject<UAudioComponent>("Audio player");
	AudioComp->SetupAttachment(RootComponent);

	ActiveMesh = CreateDefaultSubobject<UStaticMeshComponent>("Active Mesh");
	ActiveMesh->SetupAttachment(RootComponent);

	Tags.Add("DigSite");

	bReplicates = true;
}

// Called when the game starts or when spawned
void ADigSite::BeginPlay()
{
	Super::BeginPlay();
	//hiding the mesh if override is false

	RevealedMesh->SetVisibility(OverrideIsVisible, true);

	ActiveMesh->SetVisibility(OverrideIsVisible, true);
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
	switch (Type)
	{
	case EDigSiteType::Unknown:
		particleEmitter->SetAsset(FieldParticle);
		break;
	case EDigSiteType::Beach:
		particleEmitter->SetAsset(BeachParticle);
		break;
	case EDigSiteType::Field:
		particleEmitter->SetAsset(FieldParticle);
		break;
	case EDigSiteType::Mountain:
		particleEmitter->SetAsset(MountainParticle);
		break;
	case EDigSiteType::Jungle:
		particleEmitter->SetAsset(JungleParticle);
		break;
	default:
		break;
	}
}

void ADigSite::SetNumPlayers(int num)
{
	if (num > 2)
		num = 2;

	if (num < 1)
		num = 1;

	NumPlayers = num;

	if (Minigame)
		Minigame->NumPlayers = num;
}

void ADigSite::SetMinigame(AMinigame* minigame)
{
	Minigame = minigame;
	minigame->OwningDigsite = this;
}

EDigSiteType ADigSite::GetDigSiteType()
{
	return Type;
}

int ADigSite::GetNumPlayers()
{
	return NumPlayers;
}

AMinigame* ADigSite::GetMinigame()
{
	return Minigame;
}

void ADigSite::ResetDigSite()
{
	Server_ResetDigSite();
}

void ADigSite::Server_ResetDigSite_Implementation()
{
	//hides the digsite and resets its state
	SetActiveModelVisibility(false);
	SetRevealedModelVisibility(false);
	revealed = false;
	NumPlayers = 0;
	AudioComp->Stop();
	particleEmitter->Deactivate();

	Minigame = nullptr;
	Cast<ADiggingGameStateBase>(GetWorld()->GetGameState())->GetDigSiteManager()->MoveDigSite(this);
}

void ADigSite::RevealDigSite()
{
	Server_RevealDigSite();
}

void ADigSite::Server_RevealDigSite_Implementation()
{
	if (!revealed) {
		SetRevealedModelVisibility(true);
		revealed = true;

	}
}


void ADigSite::SetRevealedModelVisibility(bool isVisible)
{
		//setting the visiblilty, if overrideIsVisible is set, then it's always made visible
		if (OverrideIsVisible) {
			RevealedMesh->SetVisibility(true, false);
		}
		else {
			RevealedMesh->SetVisibility(isVisible, false);

			if (isVisible) {
				AudioComp->Play();
				particleEmitter->Activate();
				RevealedMesh->SetCollisionProfileName("BlockAllDynamic");
			}
			else {
				RevealedMesh->SetCollisionProfileName("NoCollision");

			}
		}
	
}

void ADigSite::SetActiveModelVisibility_Implementation(bool isVisible)
{
	//setting the visiblilty, if overrideIsVisible is set, then it's always made visible
	RevealedMesh->SetVisibility(false, false);
	ActiveMesh->SetVisibility(isVisible, false);
	RevealedMesh->SetCollisionProfileName("NoCollision");
	if (isVisible) {
		ActiveMesh->SetCollisionProfileName("BlockAllDynamic");
	}
	else {
		ActiveMesh->SetCollisionProfileName("NoCollision");

	}
}

void ADigSite::OnRep_SetVisibility()
{
	SetRevealedModelVisibility(revealed);
}

void ADigSite::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	// Call the Super
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Add properties to replicated for the derived class
	DOREPLIFETIME(ADigSite, revealed);
}

