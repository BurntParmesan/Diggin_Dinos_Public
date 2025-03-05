// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DinoController.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API ADinoController : public APlayerController
{
	GENERATED_BODY()

public:
	ADinoController();

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* aPawn) override;
	virtual void OnUnPossess() override;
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

	//Options
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Options")
	bool InvertLookY;

	void StartMinigame();
	void EndMinigame();

protected:
	//Movement related actions
	void OnXMovement(const struct FInputActionValue& Value);
	void OnYMovement(const struct FInputActionValue& Value);

	void OnJump(const struct FInputActionValue& Value);
	void OnJumpReleased(const struct FInputActionValue& Value);

	void OnSprint(const struct FInputActionValue& Value); 
	void OnSprintReleased(const struct FInputActionValue& Value);

	//Camera related actions
	void OnMouseMove(const struct FInputActionValue& Value);

	void OnLook(const struct FInputActionValue& Value);
	void OnLookReleased(const struct FInputActionValue& Value);

	void OnMouseZoomIn(const struct FInputActionValue& Value);
	void OnMouseZoomOut(const struct FInputActionValue& Value);

	//Other actions
	void OnInteract(const struct FInputActionValue& Value);

	void OnPhoneToggle(const struct FInputActionValue& Value);

	void OnMinigameRotate(const struct FInputActionValue& Value);

private:
	class ADinoCharacter* DinoCharacter;
	class UEnhancedInputLocalPlayerSubsystem* InputSubsystem;

	bool IsLookActive;
};
