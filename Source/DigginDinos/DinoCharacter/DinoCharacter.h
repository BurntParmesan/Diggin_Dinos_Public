// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-5-2025: Added function comments -FT
//	3-5-2025: Added phone model to player model -FT
//	3-4-2025: Replaced PhoneWidget with RootWidget -FT
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT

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
	/// <summary>
	/// Initializes the characters components and properties
	/// </summary>
	ADinoCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Camera")
	class UCameraComponent* PlayerCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Camera")
	class USpringArmComponent* SpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Phone")
	TSubclassOf<class URootUserWidget> rootWidgetTemplate;
	UPROPERTY()
	class URootUserWidget* rootWidget;
	UPROPERTY()
	class UPhoneContainerWidget* phoneWidget;

	UPROPERTY()
	class UBoneMeterPhoneApp* boneMeterApp;
	UPROPERTY()
	class UClosetPhoneApp* closetApp;
	UPROPERTY(EditAnywhere)
	class UWidgetComponent* NamePlate;

	UPROPERTY(Category = Character, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"),Replicated)
	TObjectPtr<UMeshComponent> DinoMesh;

	UPROPERTY(Category = Character, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UMeshComponent> PhoneMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Templates")
	TSubclassOf<UUserWidget> MinigameWidgetTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UNiagaraComponent* particleEmitter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UAudioComponent* AudioComp;

	UFUNCTION()
	void OnRep_PhoneVisibilityUpdate();

	virtual void OnPlayerStateChanged(APlayerState* NewPlayerState, APlayerState* OldPlayerState) override;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	UFUNCTION(BlueprintCallable)
	void OnMove(float DeltaTime, FVector OldLocation, const FVector OldVelocity);
	/// <summary>
	/// Hides and reveals the phone model in the dino's hand.
	/// </summary>
	UFUNCTION()
	void TogglePhoneMesh();

	UFUNCTION(NetMulticast, Reliable)
	void MC_TogglePhoneMesh();

	UFUNCTION()
	void SetSprintState(bool isSprinting);

	UFUNCTION(Server, Reliable)
	void Server_SetSprintState(bool isSprinting);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(Client, Reliable)

	void OnInteract();

	UFUNCTION(Server, Reliable)
	void Server_OnInteract(ADigSite* interactedSite);

	UFUNCTION(Server,Reliable)
	void Server_FindInteractedDigSite();

	UFUNCTION(NetMulticast, Reliable)
	void MC_InitMinigame(const bool isPlayer1);

	UFUNCTION(Client, Reliable)
	void EndMinigame();
	UFUNCTION(Server, Reliable)
	void Server_EndMinigame();

	 void TrackNearestDigsite();

	 //I really don't know if these should be here, someone please review.
	 //idk how else to do networking n stuff
	 //the digsites are owned by the gamestate, so you need to be on the server side to mess with them i think?

	UFUNCTION(Server, Reliable)
	void Server_TrackNearestDigsite();

	void ClearTrackedDigsite();

	UFUNCTION(Server, Reliable)
	void Server_ClearTrackedDigsite();

	void RevealTrackedDigsite();

	UFUNCTION(Server, Reliable)
	void Server_RevealTrackedDigsite();

	//the bone meter isn't replicated, so you need to go back to the client side to mess with it.
	UFUNCTION(Client, Reliable)
	void Client_StopBoneMeter();

	UFUNCTION(Server, Reliable)
	void Server_SetDinoModel(UStaticMesh* newMesh);

	UFUNCTION(NetMulticast, Reliable)
	void MC_SetDinoModel(UStaticMesh* newMesh);

	UFUNCTION(Server, Reliable)
	void Server_SetDinoMesh(UMaterial* newMat);

	UFUNCTION(NetMulticast, Reliable)
	void MC_SetDinoMesh(UMaterial* newMat);

	UFUNCTION(NetMulticast, Reliable)
	void MC_SetNameplateText(const FString& newName);

	UFUNCTION(Server, Reliable)
	void Server_SendMessage(const FString& message);

	UFUNCTION(NetMulticast, Reliable)
	void MC_SendMessage(const FString& message);
};
