// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-18-2025: Updated to account for networking -FT
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DinoController.generated.h"

UCLASS()
class DIGGINDINOS_API ADinoController : public APlayerController
{
	GENERATED_BODY()

public:
	/// <summary>
	/// constructor for the Dino Controller.
	/// </summary>
	ADinoController();
	virtual void OnPossess(APawn* aPawn) override;
	virtual void AcknowledgePossession(APawn* aPawn) override;
	virtual void OnUnPossess() override;
protected:
	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputMappingContext* InputMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputMappingContext* MinigameMappingContext;

	//Movement related actions
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* XMoveInputAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* YMoveInputAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* JumpInputAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* SprintInputAction;


	//Camera related actions
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* LookInputAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* MouseMoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* MouseZoomInAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* MouseZoomOutAction;

	//Other actions
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* InteractAction;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* PhoneToggleAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* MinigameRotateAction;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* OpenChatAction;

	//Options
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Options")
	bool InvertLookY;
	///// <summary>
	///// switches the inputmappingcontext from the dino controls to the minigame controls
	///// </summary>
	void StartMinigame();
	/// <summary>
/// switches the inputmappingcontext from the minigame controls to the dino controls
/// </summary>
	void EndMinigame();

protected:
	//Movement related actions
	
	/// <summary>
	/// triggers when there is movement input on the x axis. Moves the player
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnXMovement(const struct FInputActionValue& Value);
	/// <summary>
	/// triggers when there is movement input on the y axis. Moves the player
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnYMovement(const struct FInputActionValue& Value);

	/// <summary>
	/// triggers when the jump button is pressed. Makes the player jump
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnJump(const struct FInputActionValue& Value);
	/// <summary>
	/// triggers when the jump button is released. Makes the player stop jumping
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnJumpReleased(const struct FInputActionValue& Value);

	/// <summary>
	/// triggers when the sprint button is pressed. Makes the player sprint
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnSprint(const struct FInputActionValue& Value); 
	/// <summary>
	/// triggers when the sprint button is released. Makes the player stop sprinting
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnSprintReleased(const struct FInputActionValue& Value);

	//Camera related actions

		/// <summary>
	/// triggers when the mouse or right analog stick is moved. moves the camera
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnMouseMove(const struct FInputActionValue& Value);

	/// <summary>
	/// triggers when the look button is pressed. locks the mouse to move the camera
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnLook(const struct FInputActionValue& Value);

	/// <summary>
	/// triggers when the look button is released. unlocks the mouse to stop moving the camera
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnLookReleased(const struct FInputActionValue& Value);


	/// <summary>
	/// triggers when the zoom in button is pressed. moves the camera closer to the player
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnMouseZoomIn(const struct FInputActionValue& Value);

	/// <summary>
	/// triggers when the zoom out button is pressed. moves the camera further from the player
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnMouseZoomOut(const struct FInputActionValue& Value);

	//Other actions

	/// <summary>
	/// triggers when the interact in button is pressed. Triggers interactions with world objects
	/// </summary>
	/// <param name="Value">FInputActionValue representing the input</param>
	void OnInteract(const struct FInputActionValue& Value);

	/// <summary>
/// triggers when the phone button is pressed. toggles the phones current state
/// </summary>
/// <param name="Value">FInputActionValue representing the input</param>
	void OnPhoneToggle(const struct FInputActionValue& Value);

	/// <summary>
/// triggers when the rotate in button is pressed. rotates a piece in the minigame
/// </summary>
/// <param name="Value">FInputActionValue representing the input</param>
	void OnMinigameRotate(const struct FInputActionValue& Value);

	/// <summary>
/// triggers when the open chat button is pressed. Opens the chat
/// </summary>
/// <param name="Value">FInputActionValue representing the input</param>
	void OnOpenChat(const struct FInputActionValue& Value);

private:
	class ADinoCharacter* DinoCharacter;
	class UEnhancedInputLocalPlayerSubsystem* InputSubsystem;

	bool IsLookActive;
};
