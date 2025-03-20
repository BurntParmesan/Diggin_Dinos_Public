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
	Unknown			UMETA(DisplayName = "Unknown"),
	Square			UMETA(DisplayName = "Square"),
	BigCorner		UMETA(DisplayName = "BigCorner"),
	SmallCorner		UMETA(DisplayName = "SmallCorner"),
	Line			UMETA(DisplayName = "Line"),
	L				UMETA(DisplayName = "L"),
	T				UMETA(DisplayName = "T"),
	Count	UMETA(Hidden)
};
ENUM_RANGE_BY_COUNT(EGamePieceType, EGamePieceType::Count);

class ADigSite;
class AMinigamePiece;

//This was a UObject, but I couldn;t get it to replicate, so now it isn't, sorry
UCLASS()
class DIGGINDINOS_API AMinigame : public AActor
{
	GENERATED_BODY()
	
public:	
	AMinigame();
	// Sets default values for this actor's properties
	void Init(ADigSite* digsite);
public:	
	void CheckIndiciesAreOnGrid(TArray<int>& indices, int& anchor);
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	UPROPERTY(Replicated)
	TArray<AMinigamePiece*> Pieces;

	UPROPERTY(Replicated)
	int PiecesRemaining;
	
	UPROPERTY(Replicated)
	TArray<int> CoinIndices;

	UPROPERTY(Replicated)
	TArray<int> ArtifactIndices;

	UPROPERTY(Replicated)
	class AArtifact* Artifact;
};
