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
#include "DinoCharacterState.h"

// Sets default values
ADinoCharacter::ADinoCharacter() :
	PlayerCamera(nullptr),
	SpringArm(nullptr)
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
}

// Called when the game starts or when spawned
void ADinoCharacter::BeginPlay()
{
	Super::BeginPlay();

	//setting up root widget and phone widget
	rootWidget = CreateWidget<URootUserWidget>(GetWorld(), rootWidgetTemplate);
	phoneWidget =Cast<UPhoneContainerWidget>( rootWidget->GetWidgetFromName("PhoneContainerWidget"));
	rootWidget->AddToViewport();

	//TODO move loading to start menu
	Cast<ADinoCharacterState>(GetPlayerState())->LoadGame();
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
	PhoneMesh->ToggleVisibility();
}

