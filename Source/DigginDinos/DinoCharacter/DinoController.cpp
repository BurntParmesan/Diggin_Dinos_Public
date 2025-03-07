// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT


#include "DinoController.h"
#include "DinoCharacter.h"
#include "DiggingGameModeBase.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine.h"
#include "DinoConstants.h"
#include "GameConstants.h"
#include "DigSiteManager.h"
#include "PhoneWidget.h"
#include "BoneMeterPhoneApp.h"
#include "PhoneContainerWidget.h"
#include "DinoCharacterState.h"
#include "MinigameWidget.h"
#include "RootUserWidget.h"

ADinoController::ADinoController() :
	InputMappingContext(nullptr),
	InputSubsystem(nullptr),
	XMoveInputAction(nullptr),
	YMoveInputAction(nullptr),
	JumpInputAction(nullptr),
	SprintInputAction(nullptr),
	LookInputAction(nullptr),
	MouseMoveAction(nullptr),
	MouseZoomInAction(nullptr),
	MouseZoomOutAction(nullptr),
	DinoCharacter(nullptr),
	IsLookActive(false),
	InvertLookY(false)
{
}

void ADinoController::BeginPlay()
{
	Super::BeginPlay();
	InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (InputSubsystem != nullptr)
		InputSubsystem->AddMappingContext(InputMappingContext, 0);
	bShowMouseCursor = true;
}

void ADinoController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);
	DinoCharacter = Cast<ADinoCharacter>(aPawn);
}

void ADinoController::OnUnPossess()
{
	Super::OnUnPossess();
	DinoCharacter = nullptr;
}
void ADinoController::OnMouseMove(const struct FInputActionValue& Value)
{
	if (IsLookActive) {
		FVector2D Direction = Value.Get<FVector2D>();
		DinoCharacter->AddControllerYawInput(Direction.X);
		if (InvertLookY == true)
		{
			DinoCharacter->AddControllerPitchInput(Direction.Y * -1);
		}
		else
		{
			DinoCharacter->AddControllerPitchInput(Direction.Y);
		}
		int winsizeX;
		int winsizeY;
	GetViewportSize(winsizeX,winsizeY);
		SetMouseLocation(winsizeX/ 2, winsizeY/2);
	}
}

void ADinoController::StartMinigame()
{
	InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (InputSubsystem != nullptr)
	{
		InputSubsystem->RemoveMappingContext(InputMappingContext);
		InputSubsystem->AddMappingContext(MinigameMappingContext, 0);
	}

	DinoCharacter->rootWidget->SetVisibility(ESlateVisibility::Collapsed);
}

void ADinoController::EndMinigame()
{
	InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (InputSubsystem != nullptr)
	{
		InputSubsystem->RemoveMappingContext(MinigameMappingContext);
		InputSubsystem->AddMappingContext(InputMappingContext, 0);
	}
	DinoCharacter->rootWidget->SetVisibility(ESlateVisibility::Visible);

}

void ADinoController::OnXMovement(const FInputActionValue& Value) {
	
	float InputAmt = Value.Get<float>();

	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);
	const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	DinoCharacter->AddMovementInput(Direction, InputAmt);
}

void ADinoController::OnYMovement(const FInputActionValue& Value)
{
	float InputAmt = Value.Get<float>();
	//adjusting input based on camera rotation
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);
	const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	DinoCharacter->AddMovementInput(Direction, InputAmt);
}

void ADinoController::OnJump(const FInputActionValue& Value)
{
	DinoCharacter->Jump();
}

void ADinoController::OnJumpReleased(const FInputActionValue& Value)
{
	DinoCharacter->StopJumping();
}

void ADinoController::OnSprint(const FInputActionValue& Value)
{
	DinoCharacter->GetCharacterMovement()->MaxWalkSpeed = DinoConstants::MaxRunSpeed;
}

void ADinoController::OnSprintReleased(const FInputActionValue& Value)
{
	DinoCharacter->GetCharacterMovement()->MaxWalkSpeed = DinoConstants::MaxWalkSpeed;
}

void ADinoController::OnLook(const FInputActionValue& Value)
{

	bShowMouseCursor = false;
	IsLookActive = true;
}

void ADinoController::OnLookReleased(const FInputActionValue& Value)
{
	bShowMouseCursor = true;
	IsLookActive = false;
}

void ADinoController::OnMouseZoomIn(const FInputActionValue& Value)
{
	if (DinoCharacter->SpringArm->TargetArmLength > DinoConstants::CamMinDistance) {
		DinoCharacter->SpringArm->TargetArmLength -= DinoConstants::CamAdjustmentRate;
	}
}

void ADinoController::OnMouseZoomOut(const FInputActionValue& Value)
{
	if (DinoCharacter->SpringArm->TargetArmLength < DinoConstants::CamMaxDistance) {

		DinoCharacter->SpringArm->TargetArmLength += DinoConstants::CamAdjustmentRate;
	}
}

void ADinoController::OnInteract(const FInputActionValue& Value)
{
	 if (DinoCharacter->boneMeterApp->GetNearestDigSite() != nullptr && DinoCharacter->boneMeterApp->GetDistanceToNearestDigSite() <= GameConstants::DigSiteInteractDistance)
	{
		ADiggingGameModeBase* gamemode = Cast<ADiggingGameModeBase>(GetWorld()->GetAuthGameMode());
		gamemode->GetDigSiteManager()->StartMiniGame(DinoCharacter->boneMeterApp->GetNearestDigSite(), DinoCharacter);
		StartMinigame();
		DinoCharacter->boneMeterApp->OnStop();
	}
}

void ADinoController::OnPhoneToggle(const FInputActionValue& Value)
{
	DinoCharacter->phoneWidget->ToggleState();
	DinoCharacter->TogglePhoneMesh();
}

void ADinoController::OnMinigameRotate(const FInputActionValue& Value)
{
	Cast<ADinoCharacterState>(DinoCharacter->GetPlayerState())->GetMinigame()->RotateShape();
}

void ADinoController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (EnhancedInputComponent != nullptr) {
		EnhancedInputComponent->BindAction(MouseMoveAction, ETriggerEvent::Triggered, this, &ADinoController::OnMouseMove);

		EnhancedInputComponent->BindAction(XMoveInputAction, ETriggerEvent::Triggered, this, &ADinoController::OnXMovement);
		EnhancedInputComponent->BindAction(YMoveInputAction, ETriggerEvent::Triggered, this, &ADinoController::OnYMovement);

		EnhancedInputComponent->BindAction(JumpInputAction, ETriggerEvent::Triggered, this, &ADinoController::OnJump);
		EnhancedInputComponent->BindAction(JumpInputAction, ETriggerEvent::Completed, this, &ADinoController::OnJumpReleased);

		EnhancedInputComponent->BindAction(SprintInputAction, ETriggerEvent::Triggered, this, &ADinoController::OnSprint);
		EnhancedInputComponent->BindAction(SprintInputAction, ETriggerEvent::Completed, this, &ADinoController::OnSprintReleased);

		EnhancedInputComponent->BindAction(LookInputAction, ETriggerEvent::Triggered, this, &ADinoController::OnLook);
		EnhancedInputComponent->BindAction(LookInputAction, ETriggerEvent::Completed, this, &ADinoController::OnLookReleased);

		EnhancedInputComponent->BindAction(MouseZoomInAction, ETriggerEvent::Triggered, this, &ADinoController::OnMouseZoomIn);
		EnhancedInputComponent->BindAction(MouseZoomOutAction, ETriggerEvent::Triggered, this, &ADinoController::OnMouseZoomOut);

		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ADinoController::OnInteract);

		EnhancedInputComponent->BindAction(PhoneToggleAction, ETriggerEvent::Started, this, &ADinoController::OnPhoneToggle);

		EnhancedInputComponent->BindAction(MinigameRotateAction, ETriggerEvent::Triggered, this, &ADinoController::OnMinigameRotate);

	}

}

