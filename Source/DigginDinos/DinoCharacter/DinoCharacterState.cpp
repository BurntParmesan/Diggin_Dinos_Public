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

ADinoCharacterState::ADinoCharacterState()
{
	bReplicates = true;
	IsPhoneOpen = false;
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

void ADinoCharacterState::LoadGame()
{
    if (UDinoSaveGame* loadedGame = Cast<UDinoSaveGame>(UGameplayStatics::LoadGameFromSlot("DinoSave", 0)))
    {
        SaveGame = loadedGame;
    }
    else
    {
        SaveGame = Cast<UDinoSaveGame>(UGameplayStatics::CreateSaveGameObject(UDinoSaveGame::StaticClass()));
    }
}

void ADinoCharacterState::AsyncSaveGame()
{
    Cast<ADinoCharacter>(GetOwningController()->GetCharacter())->rootWidget->AutoSaveIcon->SetVisibility(ESlateVisibility::Visible);

    FAsyncSaveGameToSlotDelegate saveDelegate;
    saveDelegate.BindUObject(this, &ADinoCharacterState::SaveDelegateFunction);

    UGameplayStatics::AsyncSaveGameToSlot(SaveGame, "DinoSave", 0, saveDelegate);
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



void ADinoCharacterState::OnRepSetPlayerName()
{
	Cast<ADinoCharacter>(GetPlayerController()->GetCharacter())->MC_SetNameplateText(PlayerName);
}

void ADinoCharacterState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{

	// Call the Super
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Add properties to replicated for the derived class
	DOREPLIFETIME(ADinoCharacterState, PlayerName);
	DOREPLIFETIME(ADinoCharacterState, TrackedDigSite);
	DOREPLIFETIME(ADinoCharacterState, Minigame);
	DOREPLIFETIME(ADinoCharacterState, IsPhoneOpen);
}
