// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "DiggingGameInstance.h"
#include "OnlineSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include <Online/OnlineSessionNames.h>
#include "Kismet/GameplayStatics.h"
#include "OnlineSessionSettings.h"
#include "serverSelectionWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "DinoSaveGame.h"
#include "GameConstants.h"
void UDiggingGameInstance::Init()
{
    Super::Init();

    IOnlineSessionPtr OnlineSubsystem = Online::GetSessionInterface(GetWorld());
    if (OnlineSubsystem)
    {
        SessionInterface = OnlineSubsystem;
    }

    LoadGame();
}

void UDiggingGameInstance::HostGame(FString Servername)
{
    if (TSharedPtr<IOnlineSession> Session = SessionInterface.Pin())
    {
        if (Session->GetNamedSession(NAME_GameSession))
        {
            UE_LOG(LogTemp, Warning, TEXT("Session already exists, destroying before creating a new one..."));
            Session->DestroySession(NAME_GameSession);
        }

        FOnlineSessionSettings SessionSettings;
        if (GameConstants::UseSteam) {
            SessionSettings.bIsLANMatch = false;
            SessionSettings.bShouldAdvertise = true;
            SessionSettings.bUsesPresence = true;
            SessionSettings.bAllowInvites = true;
            SessionSettings.bUseLobbiesIfAvailable = true;
            SessionSettings.bAllowJoinViaPresence = true;
            SessionSettings.bAllowJoinInProgress = true;
            SessionSettings.NumPublicConnections = 8;
        }
        else {
            SessionSettings.bIsLANMatch = true;
            SessionSettings.bShouldAdvertise = true;
            SessionSettings.bUsesPresence = true;
            SessionSettings.NumPublicConnections = 8;
        }
     
        SessionSettings.Set(SETTING_MAPNAME, Servername, EOnlineDataAdvertisementType::ViaOnlineService);
        Session->OnCreateSessionCompleteDelegates.AddUObject(this, &UDiggingGameInstance::OnCreateSessionComplete);
        Session->CreateSession(0, NAME_GameSession, SessionSettings);
    }

}

void UDiggingGameInstance::OnCreateSessionComplete(FName SessionName, bool bWasSuccessful)
{
    if (bWasSuccessful)
    {
        UGameplayStatics::OpenLevel(this, "Landscape", true, "listen");
    }
}

void UDiggingGameInstance::FindGames(UServerSelectionWidget* UserWidget)
{
    if (TSharedPtr<IOnlineSession> Session = SessionInterface.Pin())
    {
        SessionSearch = MakeShareable(new FOnlineSessionSearch());
        if (GameConstants::UseSteam) {
            SessionSearch->bIsLanQuery = false;

        }
        else {
            SessionSearch->bIsLanQuery = true;

        }
        SessionSearch->MaxSearchResults = 10;
        SessionSearch->QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);
        Session->OnFindSessionsCompleteDelegates.RemoveAll(this);
        Session->OnFindSessionsCompleteDelegates.AddUObject(this, &UDiggingGameInstance::OnFindSessionsComplete);
        Session->FindSessions(0, SessionSearch.ToSharedRef());
        serverSelectionWidget = UserWidget;
    }
}

void UDiggingGameInstance::OnFindSessionsComplete(bool bWasSuccessful)
{
    if (bWasSuccessful && SessionSearch->SearchResults.Num() > 0)
    {
        if (serverSelectionWidget)
        {
            for (const FOnlineSessionSearchResult& SearchResult : SessionSearch->SearchResults)
            {
                FString MapName = SearchResult.Session.SessionSettings.Settings.Contains("MAPNAME")
                    ? *SearchResult.Session.SessionSettings.Settings.Find("MAPNAME")->Data.ToString()
                    : TEXT("Unknown Map");
                int32 MaxPlayers = SearchResult.Session.SessionSettings.NumPublicConnections;
                int32 CurrentPlayers = MaxPlayers - SearchResult.Session.NumOpenPublicConnections;
                serverSelectionWidget->OnFindSessionsComplete(MapName,CurrentPlayers,MaxPlayers);
            }
        }
    }
    else
    {
        if (serverSelectionWidget)
        {
            serverSelectionWidget->RefreshButton->SetIsEnabled(true);
        }
    }
}

void UDiggingGameInstance::LeaveSession()
{
    if (TSharedPtr<IOnlineSession> Session = SessionInterface.Pin())
    {
        Session->OnDestroySessionCompleteDelegates.AddUObject(this, &UDiggingGameInstance::OnDestroySessionComplete);
        Session->DestroySession(NAME_GameSession);
    }
}

void UDiggingGameInstance::SetPlayerName(const FString& NewName)
{
    PlayerName = NewName;
}

FString UDiggingGameInstance::GetPlayerName()
{
    return PlayerName;
}

void UDiggingGameInstance::LoadGame()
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

void UDiggingGameInstance::OnDestroySessionComplete(FName SessionName, bool bWasSuccessful)
{
    if (bWasSuccessful)
    {
        UE_LOG(LogTemp, Log, TEXT("Session destroyed successfully. Returning to MainMenu."));

        APlayerController* PlayerController = GetFirstLocalPlayerController();
        if (PlayerController)
        {
            PlayerController->ClientTravel("/Game/ThirdPerson/Maps/ModeSelectionScreen", ETravelType::TRAVEL_Absolute);
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to destroy session."));
    }
}

void UDiggingGameInstance::Shutdown()
{
    Super::Shutdown();
    LeaveSession();
}

void UDiggingGameInstance::JoinGame(int32 SessionIndex)
{
    if (!SessionSearch.IsValid() || SessionSearch->SearchResults.Num() <= SessionIndex)
        return;
    if (TSharedPtr<IOnlineSession> Session = SessionInterface.Pin())
    {
        Session->JoinSession(0, NAME_GameSession, SessionSearch->SearchResults[SessionIndex]);
        ClientTravelToSession(0, NAME_GameSession);
    }
}