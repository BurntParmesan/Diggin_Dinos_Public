// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-7-2025: Added comments to functions -FT
//	3-5-2025: Added phone model to player model -FT
//	3-4-2025: Replaced PhoneWidget with RootWidget -FT
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT

#include "DinoCharacter.h"
#include "DinoConstants.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "PhoneWidget.h"
#include "DigSite.h"
#include "PhoneContainerWidget.h"
#include "RootUserWidget.h"
#include "Components/WidgetComponent.h"
#include <Net/UnrealNetwork.h>
#include "BoneMeterPhoneApp.h"
#include <DiggingGameModeBase.h>
#include <GameConstants.h>
#include "MinigameWidget.h"
#include <DinoCharacterState.h>
#include <DiggingGameStateBase.h>
// Sets default values
ADinoCharacter::ADinoCharacter() :
	PlayerCamera(nullptr),
	SpringArm(nullptr),
	IsPhoneOpen(false)
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(GetCapsuleComponent());

	//Setting up the spring arm component
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("Spring Arm");
	SpringArm->SetupAttachment(GetCapsuleComponent());
	SpringArm->TargetArmLength = DinoConstants::DefaultCamDistance;
	SpringArm->bDoCollisionTest = true;
	SpringArm->bUsePawnControlRotation = true;

	//Setting up the camera and attaching it to the spring arm
	PlayerCamera = CreateDefaultSubobject<UCameraComponent>("Camera");
	PlayerCamera->bUsePawnControlRotation = false;
	PlayerCamera->SetupAttachment(SpringArm);

	//setting up charater movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->MaxWalkSpeed = DinoConstants::MaxWalkSpeed;

	//setting up player model
	DinoMesh = CreateDefaultSubobject<UStaticMeshComponent>("Dino Mesh");
	DinoMesh->SetupAttachment(RootComponent);

	//setting up phone model
	PhoneMesh = CreateDefaultSubobject<UStaticMeshComponent>("Phone Mesh");
	PhoneMesh->SetupAttachment(DinoMesh, FName("PhoneSocket"));

	NamePlate = CreateDefaultSubobject<UWidgetComponent>("Name Plate");
	NamePlate->SetupAttachment(RootComponent);

	//I think these are true by default but just to be sure
	bReplicates = true;
	SetReplicateMovement(true);
}

void ADinoCharacter::OnRep_PhoneVisibilityUpdate()
{
		PhoneMesh->SetVisibility(IsPhoneOpen);
}

// Called when the game starts or when spawned
void ADinoCharacter::BeginPlay()
{
	Super::BeginPlay();

	//setting up root widget and phone widget
	rootWidget = CreateWidget<URootUserWidget>(GetWorld(), rootWidgetTemplate);
	phoneWidget =Cast<UPhoneContainerWidget>( rootWidget->GetWidgetFromName("PhoneContainerWidget"));
	rootWidget->AddToViewport();
}

// Called every frame
void ADinoCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ADinoCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ADinoCharacter::TogglePhoneMesh()
{
	Server_TogglePhoneMesh();
}

void ADinoCharacter::Server_TogglePhoneMesh_Implementation()
{
	//PhoneMesh->ToggleVisibility();
	IsPhoneOpen = !IsPhoneOpen;
	OnRep_PhoneVisibilityUpdate();
}

void ADinoCharacter::SetSprintState(bool isSprinting)
{
	Server_SetSprintState(isSprinting);
}

void ADinoCharacter::Server_SetSprintState_Implementation(bool isSprinting)
{
	if (isSprinting) {
		GetCharacterMovement()->MaxWalkSpeed = DinoConstants::MaxRunSpeed;
	}
	else {
		GetCharacterMovement()->MaxWalkSpeed = DinoConstants::MaxWalkSpeed;
	}
}

void ADinoCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	// Call the Super
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Add properties to replicated for the derived class
	DOREPLIFETIME(ADinoCharacter, IsPhoneOpen);
}

void ADinoCharacter::OnInteract()
{
	//okay so, this is called on the client side,
	//then it moves to the server side to check how far they are
	//and then it gets the state to get a minigame widget
	//that minigame gets set in the player state, and then added to the viewport
	
	//this approach sets it up to appear on the servers side
	//so instead, we should create the minigame on the server, fill it's data
	//and then pass it back to the client to run 
	//tbh I'm not a big fan of having the minigame stuff all stored within a widget, if time allows or if it becomes a necessity, we should remove the ui logic from the data
	//so I think we'll need to
	//Widgets are not replicated by default, and it's strongly reccomended that you do not replicate them.
	//so that sucks.

	//new plan I guess
	//Break the minigameWidget into two classes, one for the interface, and then another for the data.
	//the player will request a minigame data object from the digsite manager (on server side)
	//it'll store that minigame data object in its state, which will get replicated
	//and then back on the client side, it'll create a minigame ui widget, and pass in that data object.
	//wahooo
	//yippie

	//go to server side, here you'll get the minigame data and pass to state, which will replicate back here
	Server_OnInteract(boneMeterApp->GetDistanceToNearestDigSite());
	//now that you have it, call start minigame to create the widget
	UMinigameWidget* minigame = CreateWidget<UMinigameWidget>(GetWorld(), MinigameWidgetTemplate);
	auto* mini = GetPlayerState<ADinoCharacterState>()->GetMinigame();
	if (mini) {
		minigame->AddToViewport();
		minigame->Init(mini);
		rootWidget->SetVisibility(ESlateVisibility::Collapsed);
		//GetPlayerState<ADinoCharacterState>()->GetMinigame()->AddToViewport();
		Client_StopBoneMeter();
	}
	else {
		UE_LOG(LogTemp, Display, TEXT("MINIGAME IS NULL FUCK"));
	}
}

void ADinoCharacter::Server_OnInteract_Implementation(const float distanceToDigsite)
{
	ADigSite* TrackedSite = Cast<ADinoCharacterState>(GetPlayerState())->TrackedDigSite;
	if (TrackedSite != nullptr && distanceToDigsite <= GameConstants::DigSiteInteractDistance)
	{
		ADiggingGameStateBase* gameState = GetWorld()->GetGameState<ADiggingGameStateBase>();
		AMinigame* minigame = GetWorld()->SpawnActor<AMinigame>(TrackedSite->GetActorLocation(), FRotator());
		minigame->SetOwner(this);
		minigame->Init(TrackedSite);
		//AMinigame* mini = gameState->GetDigSiteManager()->GetMinigame(TrackedSite, this);
		GetPlayerState<ADinoCharacterState>()->SetMinigame(minigame);
		if (GetPlayerState<ADinoCharacterState>()->GetMinigame() != nullptr) {
			//StartMinigame();
		}
	}
}

void ADinoCharacter::StartMinigame_Implementation()
{

}

void ADinoCharacter::TrackNearestDigsite()
{
	 Server_TrackNearestDigsite();
}
void ADinoCharacter::Server_TrackNearestDigsite_Implementation()
{
	ADiggingGameStateBase* gameState = GetWorld()->GetGameState<ADiggingGameStateBase>();
	Cast<ADinoCharacterState>(GetPlayerState())->TrackedDigSite = gameState->GetDigSiteManager()->GetNearestValidDigSiteToPlayer(this);
}
void ADinoCharacter::ClearTrackedDigsite()
{
	Server_ClearTrackedDigsite();
}

void ADinoCharacter::RevealTrackedDigsite()
{
	Server_RevealTrackedDigsite();
}

void ADinoCharacter::Server_RevealTrackedDigsite_Implementation()
{
	if (GetPlayerState<ADinoCharacterState>()->TrackedDigSite) {
		GetPlayerState<ADinoCharacterState>()->TrackedDigSite->Server_RevealDigSite();
	}
}

void ADinoCharacter::Server_ClearTrackedDigsite_Implementation()
{
	Cast<ADinoCharacterState>(GetPlayerState())->TrackedDigSite = nullptr;
}

void ADinoCharacter::Client_StopBoneMeter_Implementation()
{
	boneMeterApp->OnStop();
}



