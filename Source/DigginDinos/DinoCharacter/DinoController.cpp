// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-18-2025: Updated to account for networking -FT
//	3-5-2025: Added phone model to player model -FT
//	3-5-2025: Phone widgets are hidden when minigame starts -FT
//	3-5-2025: Bone meter now stops when minigame starts, no longer restarts -FT
//	3-4-2025: Replaced bone meter start and stop with Restart in oninteract -FT
//	3-3-2025: Added function comments -FT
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
#include "ChatWidget.h"
#include "TutorialManager.h"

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
	UE_LOG(LogTemp, Warning, TEXT("Dino posessed"));
	Super::OnPossess(aPawn);
	//DinoCharacter = Cast<ADinoCharacter>(aPawn);
}

void ADinoController::AcknowledgePossession(APawn* aPawn)
{
	UE_LOG(LogTemp, Warning, TEXT("Dino AcknowledgePossession"));

	Super::AcknowledgePossession(aPawn);
	DinoCharacter = Cast<ADinoCharacter>(aPawn);
}

void ADinoController::OnUnPossess()
{
	UE_LOG(LogTemp, Warning, TEXT("Dino OnUnPossess"));

	Super::OnUnPossess();
	DinoCharacter = nullptr;
}
void ADinoController::OnMouseMove(const struct FInputActionValue& Value)
{
	if (DinoCharacter) {
		//checking if player is holding down right mouse button to move the camera
		if (IsLookActive) {
			//moving the camera based on mouse direction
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
			//locking the mouse to the center of the screen
			int winsizeX;
			int winsizeY;
			GetViewportSize(winsizeX, winsizeY);
			SetMouseLocation(winsizeX / 2, winsizeY / 2);
		}
	}
}

void ADinoController::StartMinigame()
{
	//swapping the input mapping to the minigame controls
	InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (InputSubsystem != nullptr)
	{
		InputSubsystem->RemoveMappingContext(InputMappingContext);
		InputSubsystem->AddMappingContext(MinigameMappingContext, 0);
	}
	bShowMouseCursor = true;

}

void ADinoController::EndMinigame()
{ 
	if (DinoCharacter) {
		//swapping the input mapping to the dino controls
		InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
		if (InputSubsystem != nullptr)
		{
			InputSubsystem->RemoveMappingContext(MinigameMappingContext);
			InputSubsystem->AddMappingContext(InputMappingContext, 0);
		}
		//making the phone and minimap visible
		DinoCharacter->rootWidget->SetVisibility(ESlateVisibility::Visible);
	}

}

void ADinoController::OnXMovement(const FInputActionValue& Value) {
	if (DinoCharacter) {
		//applying left-right movement to the player based on camera position
		float InputAmt = Value.Get<float>();

		const FRotator Rotation = GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		DinoCharacter->AddMovementInput(Direction, InputAmt);
	}
}

void ADinoController::OnYMovement(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		//applying forward-backward movement to the player based on camera position

		float InputAmt = Value.Get<float>();
		//adjusting input based on camera rotation
		const FRotator Rotation = GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		DinoCharacter->AddMovementInput(Direction, InputAmt);
	}
}

void ADinoController::OnJump(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		DinoCharacter->Jump();
	}
}

void ADinoController::OnJumpReleased(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		DinoCharacter->StopJumping();
	}
}

void ADinoController::OnSprint(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		DinoCharacter->SetSprintState(true);
	}
}

void ADinoController::OnSprintReleased(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		DinoCharacter->SetSprintState(false);
	}
}

void ADinoController::OnLook(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		//hiding the mouse cursor, and setting IsLookActive for OnMouseMove() to use
		bShowMouseCursor = false;
		IsLookActive = true;
	}
}

void ADinoController::OnLookReleased(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		//Revealing the mouse cursor, and setting IsLookActive for OnMouseMove() to use
		bShowMouseCursor = true;
		IsLookActive = false;
	}
}

void ADinoController::OnMouseZoomIn(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		//moving the camera closer to the player if it's further than the minimum distance
		if (DinoCharacter->SpringArm->TargetArmLength > DinoConstants::CamMinDistance) {
			DinoCharacter->SpringArm->TargetArmLength -= DinoConstants::CamAdjustmentRate;
		}
	}
}

void ADinoController::OnMouseZoomOut(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		//moving the camera further from the player if it's closer than the maximum distance

		if (DinoCharacter->SpringArm->TargetArmLength < DinoConstants::CamMaxDistance) {

			DinoCharacter->SpringArm->TargetArmLength += DinoConstants::CamAdjustmentRate;
		}
	}
}

void ADinoController::OnInteract(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		DinoCharacter->OnInteract();
	}
}

void ADinoController::OnPhoneToggle(const FInputActionValue& Value)
{
	if (DinoCharacter) {

		DinoCharacter->phoneWidget->ToggleState();
		DinoCharacter->TogglePhoneMesh();

		if (GetPlayerState<ADinoCharacterState>()->TutorialManager)
		{
			GetPlayerState<ADinoCharacterState>()->TutorialManager->SetTutorialStage(ETutorialStage::StartMeter);
		}
	}
}

void ADinoController::OnMinigameRotate(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		//Cast<ADinoCharacterState>(DinoCharacter->GetPlayerState())->GetMinigame()->RotateShape();
		if (DinoCharacter->GetPlayerState<ADinoCharacterState>()->MinigameWidget) {
			DinoCharacter->GetPlayerState<ADinoCharacterState>()->MinigameWidget->RotateShape();
		}
	}
}

void ADinoController::OnOpenChat(const FInputActionValue& Value)
{
	if (DinoCharacter) {
		
		DinoCharacter->rootWidget->ChatWidget->MessageTextBox->SetFocus();
	}
}

void ADinoController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (EnhancedInputComponent != nullptr) {
		//mouse movement input
		EnhancedInputComponent->BindAction(MouseMoveAction, ETriggerEvent::Triggered, this, &ADinoController::OnMouseMove);

		//player movement input
		EnhancedInputComponent->BindAction(XMoveInputAction, ETriggerEvent::Triggered, this, &ADinoController::OnXMovement);
		EnhancedInputComponent->BindAction(YMoveInputAction, ETriggerEvent::Triggered, this, &ADinoController::OnYMovement);

		//jumping input
		EnhancedInputComponent->BindAction(JumpInputAction, ETriggerEvent::Triggered, this, &ADinoController::OnJump);
		EnhancedInputComponent->BindAction(JumpInputAction, ETriggerEvent::Completed, this, &ADinoController::OnJumpReleased);

		//sprinting input
		EnhancedInputComponent->BindAction(SprintInputAction, ETriggerEvent::Triggered, this, &ADinoController::OnSprint);
		EnhancedInputComponent->BindAction(SprintInputAction, ETriggerEvent::Completed, this, &ADinoController::OnSprintReleased);

		//looking input
		EnhancedInputComponent->BindAction(LookInputAction, ETriggerEvent::Triggered, this, &ADinoController::OnLook);
		EnhancedInputComponent->BindAction(LookInputAction, ETriggerEvent::Completed, this, &ADinoController::OnLookReleased);

		//zooming in and zooming out input
		EnhancedInputComponent->BindAction(MouseZoomInAction, ETriggerEvent::Triggered, this, &ADinoController::OnMouseZoomIn);
		EnhancedInputComponent->BindAction(MouseZoomOutAction, ETriggerEvent::Triggered, this, &ADinoController::OnMouseZoomOut);

		//digsite interaction input
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ADinoController::OnInteract);

		//phone toggle input
		EnhancedInputComponent->BindAction(PhoneToggleAction, ETriggerEvent::Started, this, &ADinoController::OnPhoneToggle);

		//minigame controls input
		EnhancedInputComponent->BindAction(MinigameRotateAction, ETriggerEvent::Triggered, this, &ADinoController::OnMinigameRotate);

		//Chat input
		EnhancedInputComponent->BindAction(OpenChatAction, ETriggerEvent::Triggered, this, &ADinoController::OnOpenChat);

	}

}

