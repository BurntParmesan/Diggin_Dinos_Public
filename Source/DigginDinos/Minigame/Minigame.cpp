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
        Pieces.Add(TTuple<EGamePieceType, int>(Val, 0));
    }

    //Randomize which pieces the player gets for this minigame
    for (int i = 0; i < GameConstants::NumInitialMiniGamePieces; i++)
    {
        int randPiece = FMath::RandRange(1, (int)EGamePieceType::Count);
        Pieces[randPiece].Value += 1;
    }

    PiecesRemaining = GameConstants::NumInitialMiniGamePieces;

    //logic from GenerateArtifacts

    //get a random artifact from a drop table based on the digsite type
    switch (digsite->GetDigSiteType())
    {
    case EDigSiteType::Jungle:
        Artifact = ArtifactList::JungleTable[FMath::RandRange(0, ArtifactList::JungleTable.Num() - 1)];
        break;
    case EDigSiteType::Beach:
        Artifact = ArtifactList::BeachTable[FMath::RandRange(0, ArtifactList::BeachTable.Num() - 1)];
        break;
    case EDigSiteType::Field:
        Artifact = ArtifactList::FieldTable[FMath::RandRange(0, ArtifactList::FieldTable.Num() - 1)];
        break;
    case EDigSiteType::Mountain:
        Artifact = ArtifactList::MountainTable[FMath::RandRange(0, ArtifactList::MountainTable.Num() - 1)];
        break;
    }

    //continue here after figuring out artifact structure
    int artifactOffset = FMath::RandRange(0, GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows);
    //use the relative coordinates from the selected artifact and the random offset to place the artifact on the grid
    for (int i = 0; i < Artifact.RelativeCoords.Num(); i++)
    {
        int index = Artifact.RelativeCoords[i].Y * GameConstants::NumMiniGameColumns + Artifact.RelativeCoords[i].X;
        ArtifactIndices.Add(index + artifactOffset);
    }

    CheckIndiciesAreOnGrid(ArtifactIndices, artifactOffset);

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

void AMinigame::CheckIndiciesAreOnGrid(TArray<int>& indices, int& anchor)
{
    indices.Sort();

    //Check if shape loops horizontally
    for (int i = 0; i < indices.Num() - 1; i++)
    {
        //Get x coordinate of a pair of indicies
        int x1 = indices[i] % GameConstants::NumMiniGameColumns;
        int x2 = indices[i + 1] % GameConstants::NumMiniGameColumns;

        //Flip x values if negative
        if (x1 < 0)
            x1 += GameConstants::NumMiniGameColumns - 1;

        if (x2 < 0)
            x2 += GameConstants::NumMiniGameColumns - 1;

        //if the x coordinates are too far apart they must be looping around the edge of the grid so we move them back onto the grid
        if (abs(x1 - x2) > 2)
        {
            //use the anchor's x position to determine which way to move the shape 
            int mouseX = anchor % GameConstants::NumMiniGameColumns;
            if (mouseX > GameConstants::NumMiniGameColumns / 2)
            {
                for (int j = 0; j < indices.Num(); j++)
                {
                    indices[j]--;
                }
            }
            else
            {
                for (int j = 0; j < indices.Num(); j++)
                {
                    indices[j]++;
                }
            }
            i = -1;
        }
    }

    //Check if indicies are too high or low
    //if the indicies are outside the range of the array move them 
    //only works because we sorted the array at the top of the function
    while (indices[0] < 0)
    {
        for (int i = 0; i < indices.Num(); i++)
        {
            indices[i] += GameConstants::NumMiniGameColumns;
        }
    }

    while (indices[indices.Num() - 1] > GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows - 1)
    {
        for (int i = 0; i < indices.Num(); i++)
        {
            indices[i] -= GameConstants::NumMiniGameColumns;
        }
    }
}