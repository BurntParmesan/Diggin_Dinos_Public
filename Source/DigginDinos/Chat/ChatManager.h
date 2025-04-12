// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	4-11-2025: Added comment block at top -FT
//	4-4-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ChatManager.generated.h"

UCLASS()
class DIGGINDINOS_API AChatManager : public AActor
{
	GENERATED_BODY()
	
public:	
	/// <summary>
	/// Creates and initializes a chat manager
	/// </summary>
	AChatManager();

protected:
	/// <summary>
	/// Called when the game starts or when spawned
	/// </summary>
	virtual void BeginPlay() override;

public:	
	/// <summary>
	/// Called every frame
	/// </summary>
	/// <param name="DeltaTime">Time since last Tick</param>
	virtual void Tick(float DeltaTime) override;

	/// <summary>
	/// Adds a message to every connected players chat widget.
	/// </summary>
	/// <param name="sender">The name of the player sending the message</param>
	/// <param name="message">The message contents</param>
	UFUNCTION()
	void SendMessageToAllPlayers(const FString& sender, const FString& message);

};
