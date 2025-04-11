// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <ArtifactList.h>
#include "Templates/Tuple.h"
#include "Minigame.generated.h"

UENUM(BlueprintType)
enum class EGamePieceType : uint8
{
	Square			UMETA(DisplayName = "Square"),
	BigCorner		UMETA(DisplayName = "BigCorner"),
	SmallCorner		UMETA(DisplayName = "SmallCorner"),
	Line			UMETA(DisplayName = "Line"),
	L				UMETA(DisplayName = "L"),
	T				UMETA(DisplayName = "T"),
	Count			UMETA(Hidden)
};
ENUM_RANGE_BY_COUNT(EGamePieceType, EGamePieceType::Count);

class ADigSite;
class AMinigamePiece;
class UMinigameWidget;

//This was a UObject, but I couldn;t get it to replicate, so now it isn't, sorry
UCLASS()
class DIGGINDINOS_API AMinigame : public AActor
{
	GENERATED_BODY()
	
public:	
	AMinigame();
	// Sets default values for this actor's properties
	void Init(ADigSite* digsite);

	/// <summary>
	/// Randomizes the Pieces array but does not update piece buttons. Should only be called before Init to make sure buttons are updated properly.
	/// </summary>
	void RandomizePieces();
public:	
	void CheckIndiciesAreOnGrid(TArray<int>& indices, int& anchor);
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/// <summary>
	/// Should only be called from server function in DinoCharacterState.
	/// </summary>
	/// <param name="indices">The indices of the hovered buttons. Buttons on the bottom grid should be (index + gridsize)</param>
	UFUNCTION(NetMulticast, Reliable)
	void MC_UpdateHoveredButtons(const TArray<int>& indices);

	/// <summary>
	/// Should only be called from server function in DinoCharacterState.
	/// </summary>
	UFUNCTION(NetMulticast, Reliable)
	void MC_UpdatePressedButtons();

	/// <summary>
	/// Should only be called from server function in DinoCharacterState.
	/// </summary>
	/// <param name="piecesRemaining">Indices in this array should represent an EGamePieceType value. Where the ints are the number of pieces of that type.</param>
	/// <param name="wasCalledByPlayer1"></param>
	UFUNCTION(NetMulticast, Reliable)
	void MC_UpdateOtherPlayerPieces(const TArray<int>& piecesRemaining, const bool wasCalledByPlayer1);

	/// <summary>
	/// Only used to sync minigame if player 2 joins after player 1 has started playing. Should only be called from server function in DinoCharacterState.
	/// </summary>
	/// <param name="indices">The indices of the cleared buttons. Buttons on the bottom grid should be (index + gridsize)</param>
	UFUNCTION(NetMulticast, Reliable)
	void MC_SyncPressedButtons(const TArray<int>& indices);

	UFUNCTION()
	void EndMinigame();

	UPROPERTY(Replicated)
	TArray<int>HiddenButtonIndices;

	UPROPERTY(Replicated)
	TArray<int> Pieces;

	TArray<int> OtherPlayerPieces;

	UPROPERTY(Replicated)
	int PiecesRemaining;
	
	UPROPERTY(Replicated)
	TArray<int> CoinIndices;

	UPROPERTY(Replicated)
	TArray<int> ArtifactIndices;

	UPROPERTY(Replicated)
	EArtifactType Artifact;

	UPROPERTY(Replicated)
	int NumPlayers;

	bool isThisClientsTurn;
	bool isPlayer1;

	UMinigameWidget* widget = nullptr;

	UPROPERTY(Replicated)
	ADigSite* OwningDigsite;
};
