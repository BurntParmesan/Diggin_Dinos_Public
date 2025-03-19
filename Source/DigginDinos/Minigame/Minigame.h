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
UCLASS()
class DIGGINDINOS_API AMinigame : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMinigame();
	AMinigame(ADigSite* digsite);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void CheckIndiciesAreOnGrid(TArray<int>& indices, int& anchor);


	//Data to store
	//all available pieces
	//the active piece
	//all artifacts
	//all coins
	//all pieces remaining
	//whatever lastAnchorIndex is

	//this can;t be a uproperty because it's a tuple
	//TODO: rework to be a class, that just holds the two properties, it's not ideal, but it is what it is
	//and update the widget to hold a reference to it, for easy value binding
	UPROPERTY()
	TArray<TTuple<EGamePieceType, int>> Pieces;

	UPROPERTY()
	int PiecesRemaining;
	
	UPROPERTY()
	TArray<int> CoinIndices;

	UPROPERTY()
	TArray<int> ArtifactIndices;

	//this can't be a uproperty because the class isnt an unreal class </3, not sure what to do now
	// it needs to be though, so we can network it
	//	TODO: rework to be a UCLASS
	//UPROPERTY()
	ArtifactList::Artifact* Artifact;
};
