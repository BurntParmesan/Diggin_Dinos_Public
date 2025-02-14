// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DinoCharacter.generated.h"

class ADigSite;

UCLASS()
class DIGGINDINOS_API ADinoCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ADinoCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Camera")
	class UCameraComponent* PlayerCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Camera")
	class USpringArmComponent* SpringArm;

	ADigSite* NearestDigSite;
	float DistanceToNearestSite;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Phone")
	TSubclassOf<class UPhoneWidget> phoneWidgetTemplate;

	UPhoneWidget* phoneWidget;

	class UBoneMeterPhoneAppWidget* boneMeterApp;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
