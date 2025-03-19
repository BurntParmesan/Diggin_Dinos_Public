// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#include "Minigame.h"
#include "GameConstants.h"
#include "DigSite.h"
#include <ArtifactList.h>

// Sets default values
AMinigame::AMinigame() :
	Pieces()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

AMinigame::AMinigame(ADigSite* digsite)
{

	//initialize a map for each piece type
	//i think this adds one called unknown lmao, I'll fix that eventually
	for (EGamePieceType Val : TEnumRange<EGamePieceType>())
	{
		Pieces.Add(TTuple<EGamePieceType,int>(Val, 0));
	}

	//Randomize which pieces the player gets for this minigame
	for (int i = 0; i < GameConstants::NumInitialMiniGamePieces; i++)
	{
		int randPiece =FMath::RandRange(1, (int)EGamePieceType::Count);
		Pieces[randPiece].Value += 1; 
	}

	PiecesRemaining = GameConstants::NumInitialMiniGamePieces;

	//logic from GenerateArtifacts
	ArtifactList::Artifact artifact;

		//get a random artifact from a drop table based on the digsite type
	switch (digsite->GetDigSiteType())
	{
	case EDigSiteType::Jungle:
		artifact = ArtifactList::JungleTable[FMath::RandRange(0, ArtifactList::JungleTable.Num() - 1)];
		break;
	case EDigSiteType::Beach:
		artifact = ArtifactList::BeachTable[FMath::RandRange(0, ArtifactList::BeachTable.Num() - 1)];
		break;
	case EDigSiteType::Field:
		artifact = ArtifactList::FieldTable[FMath::RandRange(0, ArtifactList::FieldTable.Num() - 1)];
		break;
	case EDigSiteType::Mountain:
		artifact = ArtifactList::MountainTable[FMath::RandRange(0, ArtifactList::MountainTable.Num() - 1)];
		break;
	}

	//continue here after figuring out artifact structure





	//add a random number of coins to the grid
	//needs to account for artifacts
	int numCoins = FMath::RandRange(0, GameConstants::MaxCoinsPerMinigame);
	{
		for (int i = 0; i < numCoins; i++)
		{ 

		int index = 0;
		do {
			index = FMath::RandRange(0, GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows);

		} while (!CoinIndices.Find(index));

		CoinIndices.Add(index);
		}
	}
}

// Called when the game starts or when spawned
void AMinigame::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMinigame::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

