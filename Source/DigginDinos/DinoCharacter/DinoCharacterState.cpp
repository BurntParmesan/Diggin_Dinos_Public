// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT


#include "DinoCharacterState.h"
#include "MinigameWidget.h"

#include "Engine/World.h"
#include "DiggingGameStateBase.h"
#include <Net/UnrealNetwork.h>
#include "Minigame.h"
#include "DinoSaveGame.h"
#include "Components/Image.h"
#include "DinoCharacter.h"
#include "RootUserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "DinoCharacter.h"
#include "DiggingGameInstance.h"
#include "TutorialManager.h"

ADinoCharacterState::ADinoCharacterState()
{
	bReplicates = true;
	IsPhoneOpen = false;
}

void ADinoCharacterState::BeginPlay()
{
    SaveGame = Cast<UDiggingGameInstance>(GetGameInstance())->SaveGame;
        if (!SaveGame->HasCompletedTutorial)
        {
            TutorialManager = GetWorld()->SpawnActor<ATutorialManager>();
            TutorialManager->Character = this;
            //TutorialManager->RootWidget = Cast<ADinoCharacter>(GetPlayerController()->GetCharacter())->rootWidget;
            //TutorialManager->SetTutorialStage(ETutorialStage::OpenPhone);
        }
    
}

AMinigame* ADinoCharacterState::GetMinigame()
{
    return Minigame;
}

void ADinoCharacterState::SetMinigame(AMinigame* minigame)
{
	
    Minigame = minigame;

}

void ADinoCharacterState::SaveArtifact(EArtifactType artifact, int numCoins)
{
    if (SaveGame->Artifacts.Contains(artifact) != true)
    {
        SaveGame->Artifacts.Add(artifact);
    }
    else
    {
        AddMoney(ArtifactList::ArtifactList[artifact].CoinValue);
    }

    AddMoney(numCoins);

    AsyncSaveGame();
}

void ADinoCharacterState::AddMoney(int money)
{
    if (money > 0)
    {
        SaveGame->Money += money;
    }
}

bool ADinoCharacterState::SubtractMoney(int money)
{
    if (SaveGame->Money >= money && money > 0)
    {
        SaveGame->Money -= money;
        return true;
    }

    return false;
}

void ADinoCharacterState::SetTutorialCompletion(bool state)
{
    SaveGame->HasCompletedTutorial = state;
}

void ADinoCharacterState::AsyncSaveGame()
{
    Cast<ADinoCharacter>(GetOwningController()->GetCharacter())->rootWidget->AutoSaveIcon->SetVisibility(ESlateVisibility::Visible);

    FAsyncSaveGameToSlotDelegate saveDelegate;
    saveDelegate.BindUObject(this, &ADinoCharacterState::SaveDelegateFunction);

    UGameplayStatics::AsyncSaveGameToSlot(SaveGame, "DinoSave", 0, saveDelegate);
}

void ADinoCharacterState::Server_UpdatePressedButtons_Implementation()
{
    if(Minigame)
    Minigame->MC_UpdatePressedButtons();
}

void ADinoCharacterState::Server_UpdateOtherPlayerPieces_Implementation(const TArray<int>& piecesRemaining, const bool wasCalledByPlayer1)
{
    if(Minigame)
    Minigame->MC_UpdateOtherPlayerPieces(piecesRemaining, wasCalledByPlayer1);
}

void ADinoCharacterState::Server_UpdateHoveredButtons_Implementation(const TArray<int>& indices)
{
    if (Minigame)
    Minigame->MC_UpdateHoveredButtons(indices);
}

void ADinoCharacterState::Server_SyncPressedButtons_Implementation(const TArray<int>& indices)
{
    if (Minigame)
    Minigame->MC_SyncPressedButtons(indices);
}

void ADinoCharacterState::SaveDelegateFunction(const FString& SlotName, const int32 UserIndex, bool bSuccess)
{
    FTimerHandle timer;
    GetWorldTimerManager().SetTimer(timer, this, &ADinoCharacterState::HideAutoSaveIcon, 2.0f, false);
}

void ADinoCharacterState::HideAutoSaveIcon()
{
    Cast<ADinoCharacter>(GetOwningController()->GetCharacter())->rootWidget->AutoSaveIcon->SetVisibility(ESlateVisibility::Hidden);
}


void ADinoCharacterState::OnRepSetMinigame()
{
    if (Minigame)
    {
        if (Minigame->NumPlayers == 1)
        {
            Cast<ADinoCharacter>(GetPawn())->MC_InitMinigame(true);
        }
        else
        {
            Cast<ADinoCharacter>(GetPawn())->MC_InitMinigame(false);
        }
    } 
}

void ADinoCharacterState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{

	// Call the Super
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADinoCharacterState, TrackedDigSite);
	DOREPLIFETIME(ADinoCharacterState, Minigame);
	DOREPLIFETIME(ADinoCharacterState, IsPhoneOpen);
}
