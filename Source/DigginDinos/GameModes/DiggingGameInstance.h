// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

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
	void Init();
	void HostGame(FString Servername);
	void FindGames(class UServerSelectionWidget* UserWidget);
	void JoinGame(int32 SessionIndex);
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	void LeaveSession();
	FString GetPlayerName();

	void LoadGame();

	UPROPERTY()
	UDinoSaveGame* SaveGame = nullptr;

private:
	TWeakPtr<IOnlineSession> SessionInterface;
	TSharedPtr<FOnlineSessionSearch> SessionSearch;

	void OnFindSessionsComplete(bool bWasSuccessful);

	void SetPlayerName(const FString& NewName);


	void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful);

	void Shutdown();


	UServerSelectionWidget* serverSelectionWidget;

	FString PlayerName;

};
