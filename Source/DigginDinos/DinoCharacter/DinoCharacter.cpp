// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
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

// Sets default values
ADinoCharacter::ADinoCharacter() :
	PlayerCamera(nullptr),
	SpringArm(nullptr)
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(GetCapsuleComponent());

	SpringArm = CreateDefaultSubobject<USpringArmComponent>("Spring Arm");
	SpringArm->SetupAttachment(GetCapsuleComponent());
	SpringArm->TargetArmLength = DinoConstants::DefaultCamDistance;
	SpringArm->bDoCollisionTest = true;
	SpringArm->bUsePawnControlRotation = true;

	PlayerCamera = CreateDefaultSubobject<UCameraComponent>("Camera");
	PlayerCamera->bUsePawnControlRotation = false;
	PlayerCamera->SetupAttachment(SpringArm);

	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->MaxWalkSpeed = DinoConstants::MaxWalkSpeed;

	DinoMesh = CreateDefaultSubobject<UStaticMeshComponent>("Dino Mesh");
	DinoMesh->SetupAttachment(RootComponent);

	PhoneMesh = CreateDefaultSubobject<UStaticMeshComponent>("Phone Mesh");
	PhoneMesh->SetupAttachment(DinoMesh, FName("PhoneSocket"));
}

// Called when the game starts or when spawned
void ADinoCharacter::BeginPlay()
{
	Super::BeginPlay();

	//phoneWidget = GetWorld()->SpawnActor<UPhoneWidget>(phoneWidgetTemplate);
	rootWidget = CreateWidget<URootUserWidget>(GetWorld(), rootWidgetTemplate);
	phoneWidget =Cast<UPhoneContainerWidget>( rootWidget->GetWidgetFromName("PhoneContainerWidget"));
	rootWidget->AddToViewport();
	//GetWorld()->GetGameViewport()->AddToRoot()
	//phoneWidget->SetState(EPhoneState::Inactive);
}

// Called every frame
void ADinoCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//GEngine->ClearOnScreenDebugMessages();
	//if (NearestDigSite != nullptr)
	//{
	//	DistanceToNearestSite = GetDistanceTo(NearestDigSite);
	//	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("the distance to the nearest dig site is %f"), DistanceToNearestSite));
	//}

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

