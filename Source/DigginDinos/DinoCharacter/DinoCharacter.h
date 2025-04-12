// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//  3-15-2025: Began networking changes - FT
//	3-7-2025: Added comments to functions -FT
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

	/// <summary>
	/// Triggered when phone is opened or closed, shows or hides the phone model. 
	/// </summary>
	UFUNCTION()
	void OnRep_PhoneVisibilityUpdate();

	/// <summary>
	/// Triggered when player state changes, sets the nameplate name
	/// </summary>
	/// <param name="NewPlayerState">the new playerstate</param>
	/// <param name="OldPlayerState">the old playerstate</param>
	virtual void OnPlayerStateChanged(APlayerState* NewPlayerState, APlayerState* OldPlayerState) override;
protected:
	/// <summary>
	/// Called when the game starts or when spawned
	/// </summary>
	virtual void BeginPlay() override;

public:	

	/// <summary>
	/// Called every frame
	/// </summary>
	/// <param name="DeltaTime">time since last Tick</param>
	virtual void Tick(float DeltaTime) override;

	/// <summary>
	///  Called to bind functionality to input
	/// </summary>
	/// <param name="PlayerInputComponent">The player input component to use</param>
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	/// <summary>
	/// triggered when the player moves, used to trigger footstep sounds
	/// </summary>
	/// <param name="DeltaTime">Time since last tick</param>
	/// <param name="OldLocation">the location in the last frame</param>
	/// <param name="OldVelocity">the location in the current frame</param>
	UFUNCTION(BlueprintCallable)
	void OnMove(float DeltaTime, FVector OldLocation, const FVector OldVelocity);
	/// <summary>
	/// Hides and reveals the phone model in the dino's hand.
	/// </summary>
	UFUNCTION()
	void TogglePhoneMesh();

	/// <summary>
	/// Hides and reveals the phone model in the dino's hand.
	/// </summary>
	UFUNCTION(NetMulticast, Reliable)
	void MC_TogglePhoneMesh();

	/// <summary>
	/// Changes the player's max speed
	/// </summary>
	/// <param name="isSprinting">if the player is sprinting or not</param>
	UFUNCTION()
	void SetSprintState(bool isSprinting);

	/// <summary>
	/// Changes the player's max speed
	/// </summary>
	/// <param name="isSprinting"></param>
	UFUNCTION(Server, Reliable)
	void Server_SetSprintState(bool isSprinting);

	/// <summary>
	/// Specifies which properties should be replicated
	/// </summary>
	/// <param name="OutLifetimeProps"></param>
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/// <summary>
	/// Interacts with a digsite if nearby.
	/// </summary>
	UFUNCTION(Client, Reliable)
	void OnInteract();

	/// <summary>
	/// Server side interaction logic for OnInteract and Server_FindInteractedDigSite()
	/// </summary>
	/// <param name="interactedSite">the digsite to interact with</param>
	UFUNCTION(Server, Reliable)
	void Server_OnInteract(ADigSite* interactedSite);

	/// <summary>
	/// Calls Server_OnInteract if player is near a digsite
	/// </summary>
	UFUNCTION(Server,Reliable)
	void Server_FindInteractedDigSite();

	/// <summary>
	/// Initializes the minigame
	/// </summary>
	/// <param name="isPlayer1">if the player is player 1</param>
	UFUNCTION(NetMulticast, Reliable)
	void MC_InitMinigame(const bool isPlayer1);

	/// <summary>
	/// ends the minigame, enabling the players input, and calling server side logic.
	/// </summary>
	UFUNCTION(Client, Reliable)
	void EndMinigame();

	/// <summary>
	/// Server side logic for EndMinigame.
	/// </summary>
	UFUNCTION(Server, Reliable)
	void Server_EndMinigame();

	 /// <summary>
	 /// sets the tracked digsite to the closest one. Calls Server_TrackNearestDigsite
	 /// </summary>
	 void TrackNearestDigsite();

	/// <summary>
	/// Server side logic for TrackNearestDigsite
	/// </summary>
	UFUNCTION(Server, Reliable)
	void Server_TrackNearestDigsite();

	/// <summary>
	/// clears the tracked digsite, calls Server_ClearTrackedDigsite
	/// </summary>
	void ClearTrackedDigsite();

	/// <summary>
	/// Server side logic for ClearTrackedDigsite
	/// </summary>
	UFUNCTION(Server, Reliable)
	void Server_ClearTrackedDigsite();

	/// <summary>
	/// Reveals the tracked digsite, calls Server_RevealTrackedDigsite()
	/// </summary>
	void RevealTrackedDigsite();

	/// <summary>
	/// Server side logic for RevealTrackedDigsite.
	/// </summary>
	UFUNCTION(Server, Reliable)
	void Server_RevealTrackedDigsite();

	/// <summary>
	/// Stops the bone meter's search function
	/// </summary>
	UFUNCTION(Client, Reliable)
	void Client_StopBoneMeter();

	/// <summary>
	/// Sets the characters player model, calls MC_SetDinoModel.
	/// </summary>
	/// <param name="newMesh"> the model to switch to</param>
	UFUNCTION(Server, Reliable)
	void Server_SetDinoModel(UStaticMesh* newMesh);

	/// <summary>
	/// Multicast logic for Server_SetDinoModel
	/// </summary>
	/// <param name="newMesh">the model to switch to</param>
	UFUNCTION(NetMulticast, Reliable)
	void MC_SetDinoModel(UStaticMesh* newMesh);

	/// <summary>
	/// Sets the player's material, calls MC_SetDinoMesh
	/// </summary>
	/// <param name="newMat"> the material to switch to</param>
	UFUNCTION(Server, Reliable)
	void Server_SetDinoMesh(UMaterial* newMat);

	/// <summary>
	/// Multicast logic for Server_SetDinoMesh
	/// </summary>
	/// <param name="newMat">The material to switch to</param>
	UFUNCTION(NetMulticast, Reliable)
	void MC_SetDinoMesh(UMaterial* newMat);

	/// <summary>
	/// Sets the nameplate text to the specified string
	/// </summary>
	/// <param name="newName">the new name</param>
	UFUNCTION(NetMulticast, Reliable)
	void MC_SetNameplateText(const FString& newName);

	/// <summary>
	/// Sends a message to all players, calls MC_SendMessage
	/// </summary>
	/// <param name="message">the message string to send</param>
	UFUNCTION(Server, Reliable)
	void Server_SendMessage(const FString& message);

	/// <summary>
	/// Multicast implementation for Server_SendMessage
	/// </summary>
	/// <param name="message">The message string to send</param>
	UFUNCTION(NetMulticast, Reliable)
	void MC_SendMessage(const FString& message);
};
