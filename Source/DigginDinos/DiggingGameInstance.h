// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "DiggingGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UDiggingGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	void Init();
	void HostGame();
	void FindGames(class UserverSelectionWidget* UserWidget);
	void JoinGame(int32 SessionIndex);
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	void LeaveSession();
	FString GetPlayerName();

private:
	TWeakPtr<IOnlineSession> SessionInterface;
	TSharedPtr<FOnlineSessionSearch> SessionSearch;

	void OnFindSessionsComplete(bool bWasSuccessful);

	void SetPlayerName(const FString& NewName);


	void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful);

	void Shutdown();


	UserverSelectionWidget* serverSelectionWidget;

	FString PlayerName;

};
