// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//  3-15-2025: Began networking changes - FT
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
#include "DinoController.h"
#include "Engine/GameEngine.h"
#include "NameplateWidget.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/AudioComponent.h"
#include "TutorialManager.h"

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

	//setting up the nameplate widget
	NamePlate = CreateDefaultSubobject<UWidgetComponent>("Name Plate");
	NamePlate->SetupAttachment(RootComponent);

	//setting up particle emitter
	particleEmitter = CreateDefaultSubobject<UNiagaraComponent>("Particle Emitter");
	particleEmitter->SetupAttachment(RootComponent);

	//setting up audio component
	AudioComp = CreateDefaultSubobject<UAudioComponent>("Audio player");
	AudioComp->SetupAttachment(RootComponent);

	//setting up replication
	SetReplicates(true);
	SetReplicateMovement(true);
	bAlwaysRelevant = true;
}

void ADinoCharacter::OnRep_PhoneVisibilityUpdate()
{
	//apply new visibility
	PhoneMesh->SetVisibility(GetPlayerState<ADinoCharacterState>()->IsPhoneOpen);
}

void ADinoCharacter::OnPlayerStateChanged(APlayerState* NewPlayerState, APlayerState* OldPlayerState)
{
	if (NewPlayerState) {
		MC_SetNameplateText(NewPlayerState->GetPlayerName());
	}

}

// Called when the game starts or when spawned
void ADinoCharacter::BeginPlay()
{
	Super::BeginPlay();
	

	if (IsLocallyControlled()) {
		//setting up root widget and phone widget
		rootWidget = CreateWidget<URootUserWidget>(GetWorld(), rootWidgetTemplate);
		phoneWidget =Cast<UPhoneContainerWidget>( rootWidget->GetWidgetFromName("PhoneContainerWidget"));
		rootWidget->AddToViewport();
		NamePlate->SetVisibility(false);

		ATutorialManager* tutorialManager = Cast<ADinoCharacterState>(GetPlayerState())->TutorialManager;
		if (tutorialManager)
		{
			tutorialManager->RootWidget = rootWidget;
			tutorialManager->SetTutorialStage(ETutorialStage::OpenPhone);
		}

	}
	OnCharacterMovementUpdated.AddDynamic(this, &ADinoCharacter::OnMove);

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

void ADinoCharacter::OnMove(float DeltaTime, FVector OldLocation, const FVector OldVelocity)
{
	//play audio if player is moving
	if (OldVelocity != FVector::Zero()) {
		if (!AudioComp->IsPlaying()) {
			AudioComp->Play();
		}
	}
	else {
		AudioComp->Stop();
	}
}

void ADinoCharacter::TogglePhoneMesh()
{
	MC_TogglePhoneMesh();
}

void ADinoCharacter::MC_TogglePhoneMesh_Implementation()
{
	//opens phone if closed, closes phone if open
	GetPlayerState<ADinoCharacterState>()->IsPhoneOpen = !GetPlayerState<ADinoCharacterState>()->IsPhoneOpen;
	PhoneMesh->SetVisibility(GetPlayerState<ADinoCharacterState>()->IsPhoneOpen);

}

void ADinoCharacter::SetSprintState(bool isSprinting)
{
	Server_SetSprintState(isSprinting);
}

void ADinoCharacter::Server_SetSprintState_Implementation(bool isSprinting)
{
	if (isSprinting) {
		GetCharacterMovement()->MaxWalkSpeed = DinoConstants::MaxRunSpeed;
		particleEmitter->Activate();
	}
	else {
		GetCharacterMovement()->MaxWalkSpeed = DinoConstants::MaxWalkSpeed;
		particleEmitter->Deactivate();
	}
}

void ADinoCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	// Call the Super
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Add properties to replicated for the derived class
	DOREPLIFETIME(ADinoCharacter, DinoMesh);
}

void ADinoCharacter::OnInteract_Implementation()
{
	//check if tracked digsite is close enough
	float dist = boneMeterApp->GetDistanceToNearestDigSite();
	ADigSite* trackedSite = Cast<ADinoCharacterState>(GetPlayerState())->TrackedDigSite;
	if (dist <= GameConstants::DigSiteInteractDistance && trackedSite != nullptr)
	{
		Server_OnInteract(trackedSite);
	}
	else
	{
		//find a digsite that another player might be using
		Server_FindInteractedDigSite();
	}
}

void ADinoCharacter::Server_FindInteractedDigSite_Implementation()
{
	//check distance to digsite
	ADiggingGameStateBase* gameState = GetWorld()->GetGameState<ADiggingGameStateBase>();
	ADigSite* closestSite = gameState->GetDigSiteManager()->GetNearestValidDigSiteToPlayer(this, 0);
	float dist = this->GetDistanceTo(closestSite);
	if (dist <= GameConstants::DigSiteInteractDistance)
	{
		//update tutorial if in progress
		if (GetPlayerState<ADinoCharacterState>()->TutorialManager)
		{
			GetPlayerState<ADinoCharacterState>()->TutorialManager->SetTutorialStage(ETutorialStage::SelectBlock);
		}
		Server_OnInteract(closestSite);
	}
}

void ADinoCharacter::Server_OnInteract_Implementation(ADigSite* interactedSite)
{
	//check if digsite is valid
	ADigSite* TrackedSite = Cast<ADinoCharacterState>(GetPlayerState())->TrackedDigSite;
	if (TrackedSite == interactedSite && TrackedSite != nullptr)
	{
		if (TrackedSite->GetNumPlayers() == 0)
		{
			//create minigame if no players
			AMinigame* minigame = GetWorld()->SpawnActor<AMinigame>(TrackedSite->GetActorLocation(), FRotator());
			//minigame->SetOwner(this);
			minigame->Init(TrackedSite);
			GetPlayerState<ADinoCharacterState>()->SetMinigame(minigame);
			TrackedSite->SetMinigame(minigame);
			TrackedSite->SetNumPlayers(1);

			if (HasAuthority())
			{
				MC_InitMinigame(true);
				TrackedSite->SetActiveModelVisibility(true);
			}
		}
		else if (TrackedSite->GetNumPlayers() == 1)
		{
			//join minigame in progress
			TrackedSite->SetNumPlayers(2);
			GetPlayerState<ADinoCharacterState>()->SetMinigame(TrackedSite->GetMinigame());

			if (HasAuthority())
			{
				MC_InitMinigame(false);
			}
		}
	}
	else if (TrackedSite != interactedSite && interactedSite->revealed == true && interactedSite->GetNumPlayers() == 1)
	{
		//join minigame in progress
		interactedSite->SetNumPlayers(2);
		GetPlayerState<ADinoCharacterState>()->SetMinigame(interactedSite->GetMinigame());

		if (HasAuthority())
		{
			MC_InitMinigame(false);
		}
	}
}

void ADinoCharacter::MC_InitMinigame_Implementation(const bool isPlayer1)
{
	if (IsLocallyControlled())
	{
		//create minigame widget and show to player
		UMinigameWidget* minigameWidget = CreateWidget<UMinigameWidget>(GetWorld(), MinigameWidgetTemplate);
		ADinoCharacterState* gamestate = GetPlayerState<ADinoCharacterState>();
		auto* minigame = gamestate->GetMinigame();
		if (minigame) {
			minigame->RandomizePieces();
			minigame->isThisClientsTurn = isPlayer1;
			minigame->isPlayer1 = isPlayer1;

			gamestate->Server_UpdateOtherPlayerPieces(minigame->Pieces, isPlayer1);

			minigame->widget = minigameWidget;
			minigameWidget->AddToViewport();
			minigameWidget->Init(minigame);
			minigameWidget->SetCharacterState(Cast<ADinoCharacterState>(GetPlayerState()));
			gamestate->MinigameWidget = minigameWidget;

			if (GetPlayerState<ADinoCharacterState>()->TutorialManager)
			{
				GetPlayerState<ADinoCharacterState>()->TutorialManager->SetTutorialStage(ETutorialStage::SelectBlock);
			}

			rootWidget->SetVisibility(ESlateVisibility::Collapsed);
			Client_StopBoneMeter();

			GetController<ADinoController>()->StartMinigame();

		}
	}
}

void ADinoCharacter::EndMinigame_Implementation()
{
	Server_EndMinigame();
	GetController<ADinoController>()->EndMinigame();

}
void ADinoCharacter::Server_EndMinigame_Implementation()
{
	Cast<ADinoCharacterState>(GetPlayerState())->GetMinigame()->OwningDigsite->ResetDigSite();
	Cast<ADinoCharacterState>(GetPlayerState())->SetMinigame(nullptr);=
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

void ADinoCharacter::Server_SetDinoMesh_Implementation(UMaterial* newMat)
{
	MC_SetDinoMesh(newMat);
}

void ADinoCharacter::MC_SetDinoMesh_Implementation(UMaterial* newMat)
{
	GetComponentByClass<UStaticMeshComponent>()->SetMaterial(0, newMat);

}

void ADinoCharacter::Server_SetDinoModel_Implementation(UStaticMesh* newMesh)
{
	MC_SetDinoModel(newMesh);
}

void ADinoCharacter::MC_SetDinoModel_Implementation(UStaticMesh* newMesh)
{
	GetComponentByClass<UStaticMeshComponent>()->SetStaticMesh(newMesh);
	//move phone to new socket position
	PhoneMesh->DetachFromParent();
	PhoneMesh->AttachToComponent(GetComponentByClass<UStaticMeshComponent>(),FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName("PhoneSocket"));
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
void ADinoCharacter::MC_SetNameplateText_Implementation(const FString& newName)
{
	NamePlate->InitWidget();
	Cast<UNameplateWidget>(NamePlate->GetWidget())->SetNameText(FText::FromString(newName));
}

void ADinoCharacter::Server_SendMessage_Implementation(const FString& message)
{
	MC_SendMessage(message);
}

void ADinoCharacter::MC_SendMessage_Implementation(const FString& message)
{
	ADiggingGameStateBase* gameState = GetWorld()->GetGameState<ADiggingGameStateBase>();
	AChatManager* chatMan = gameState->GetChatManager();
	chatMan->SendMessageToAllPlayers(GetPlayerState<ADinoCharacterState>()->GetPlayerName(), message);
}
