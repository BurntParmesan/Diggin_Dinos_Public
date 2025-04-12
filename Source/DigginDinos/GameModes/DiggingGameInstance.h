// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	4-11-2025: Added comment block at top -FT
//	4-4-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "DiggingGameInstance.generated.h"

/**
 * 
 */

class UDinoSaveGame;

UCLASS()
class DIGGINDINOS_API UDiggingGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:

	/// <summary>
	/// initializes SessionInterface and loads save game
	/// </summary>
	void Init();

	/// <summary>
	/// Creates a new session
	/// </summary>
	/// <param name="Servername">Name to use when advertising server</param>
	void HostGame(FString Servername);

	/// <summary>
	/// Searches for other sessions
	/// </summary>
	/// <param name="UserWidget">The widget to output search result to</param>
	void FindGames(class UServerSelectionWidget* UserWidget);

	/// <summary>
	/// Joins a session from the list.
	/// </summary>
	/// <param name="SessionIndex">the sessions index in the SessionSearch results </param>
	void JoinGame(int32 SessionIndex);

	/// <summary>
	/// triggered when the session is created, moves player to newly created game
	/// </summary>
	/// <param name="SessionName">The session name</param>
	/// <param name="bWasSuccessful">if the session was created successfully or not</param>
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);

	/// <summary>
	/// ends a session
	/// </summary>
	void LeaveSession();

	/// <summary>
	/// loads the player's save file
	/// </summary>
	void LoadGame();

	UPROPERTY()
	UDinoSaveGame* SaveGame = nullptr;

private:
	TWeakPtr<IOnlineSession> SessionInterface;
	TSharedPtr<FOnlineSessionSearch> SessionSearch;


	/// <summary>
	/// triggered when session search is complete
	/// </summary>
	/// <param name="bWasSuccessful">if the search was complete</param>
	void OnFindSessionsComplete(bool bWasSuccessful);

	/// <summary>
	/// Triggered when the session is destroyed
	/// </summary>
	/// <param name="SessionName">the session name </param>
	/// <param name="bWasSuccessful"> if it was successful</param>
	void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful);

	/// <summary>
	/// shuts a session down
	/// </summary>
	void Shutdown();


	UServerSelectionWidget* serverSelectionWidget;

};
