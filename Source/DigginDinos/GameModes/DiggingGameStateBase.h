// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-18-2025: Updated to account for networking -FT

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "ChatManager.h"
#include "DigSiteManager.h"
#include "DiggingGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API ADiggingGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	public:
		ADiggingGameStateBase();
	/// <summary>
/// Returns the digsite manager
/// </summary>
/// <returns>A reference to the digsite manager</returns>
	ADigSiteManager* GetDigSiteManager();

	/// <summary>
/// Returns the chat manager
/// </summary>
/// <returns>A reference to the chat manager</returns>
	AChatManager* GetChatManager() { return ChatManager; }
protected:
	/// <summary>
	/// Instanciates digsite manager
	/// </summary>
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnyWhere, Category = "Templates")
	TSubclassOf<ADigSiteManager> DigSiteManagerTemplate;

	UPROPERTY(EditAnyWhere, Category = "Templates")
	TSubclassOf<AChatManager> ChatManagerTemplate;
private:
	ADigSiteManager* DigSiteManager;

	AChatManager* ChatManager;
};
