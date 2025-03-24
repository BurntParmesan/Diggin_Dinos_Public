// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//  3-5-2025: Added function summaries -FT
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "DinoCharacterState.generated.h"

class UMinigameWidget;
class AMinigame;
UCLASS()
class DIGGINDINOS_API ADinoCharacterState : public APlayerState
{
	GENERATED_BODY()
	

public:
	ADinoCharacterState();

	/// <summary>
	/// Returns the current minigame
	/// </summary>
	/// <returns>A UMinigamewidget pointer to the current minigame</returns>
	AMinigame* GetMinigame();

	/// <summary>
	/// sets the current minigame
	/// </summary>
	/// <param name="minigame">A UMinigameWidget pointer to store </param>
	void SetMinigame(AMinigame* minigame);
	UFUNCTION()
	void OnRepSetPlayerName();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	UPROPERTY(Replicated)
	AMinigame* Minigame;

public:
	UPROPERTY(ReplicatedUsing = OnRepSetPlayerName)
	FString PlayerName = "TEST";

	UPROPERTY(Replicated)
	class ADigSite* TrackedDigSite;

	UPROPERTY(Replicated)
	bool IsPhoneOpen;

	UMinigameWidget* MinigameWidget;

};
