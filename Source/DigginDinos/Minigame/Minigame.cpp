// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#include "Minigame.h"
#include "GameConstants.h"
#include "DigSite.h"
#include "MinigameWidget.h"
#include <ArtifactList.h>
#include <Net/UnrealNetwork.h>
#include "DiggingGameStateBase.h"
#include "DinoCharacterState.h"

#define ActiveArtifact ArtifactList::ArtifactList[Artifact]

AMinigame::AMinigame()
{
    bReplicates = true;
    bAlwaysRelevant = true;
}

void AMinigame::Init(ADigSite* digsite)
{
    RandomizePieces();

    PiecesRemaining = GameConstants::NumInitialMiniGamePieces;

    Artifact = EArtifactType::Skull;
    //get a random artifact from a drop table based on the digsite type
    switch (digsite->GetDigSiteType())
    {
    case EDigSiteType::Jungle:
        Artifact = ArtifactList::JungleTable[FMath::RandRange(0, ArtifactList::JungleTable.Num() - 1)].Type;
        break;
    case EDigSiteType::Beach:
        Artifact = ArtifactList::BeachTable[FMath::RandRange(0, ArtifactList::BeachTable.Num() - 1)].Type;
        break;
    case EDigSiteType::Field:
        Artifact = ArtifactList::FieldTable[FMath::RandRange(0, ArtifactList::FieldTable.Num() - 1)].Type;
        break;
    case EDigSiteType::Mountain:
        Artifact = ArtifactList::MountainTable[FMath::RandRange(0, ArtifactList::MountainTable.Num() - 1)].Type;
        break;
    }

    //continue here after figuring out artifact structure
    int artifactOffset = FMath::RandRange(0, GameConstants::NumMiniGameColumns * GameConstants::NumMiniGameRows);
    //use the relative coordinates from the selected artifact and the random offset to place the artifact on the grid
    for (int i = 0; i < ActiveArtifact.RelativeCoords.Num(); i++)
    {
        int index = ActiveArtifact.RelativeCoords[i].Y * GameConstants::NumMiniGameColumns + ActiveArtifact.RelativeCoords[i].X;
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
            } while (CoinIndices.Find(index) != INDEX_NONE || ArtifactIndices.Find(index) != INDEX_NONE);

            CoinIndices.Add(index);
        }
    }
}

void AMinigame::RandomizePieces()
{
    Pieces.Empty();

    //initialize a map for each piece type
    for (EGamePieceType Val : TEnumRange<EGamePieceType>())
    {
        Pieces.Add(0);
    }

    //Randomize which pieces the player gets for this minigame
    for (int i = 0; i < GameConstants::NumInitialMiniGamePieces; i++)
    {
        int randPiece = FMath::RandRange(0, (int)EGamePieceType::Count - 1);
        Pieces[randPiece] += 1;
    }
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

void AMinigame::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    // Call the Super
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    // Add properties to replicated for the derived class
    DOREPLIFETIME(AMinigame, Pieces);
    DOREPLIFETIME(AMinigame, PiecesRemaining);
    DOREPLIFETIME(AMinigame, CoinIndices);
    DOREPLIFETIME(AMinigame, ArtifactIndices);
    DOREPLIFETIME(AMinigame, Artifact);
    DOREPLIFETIME(AMinigame, NumPlayers);
    DOREPLIFETIME(AMinigame, HiddenButtonIndices);
    DOREPLIFETIME(AMinigame, OwningDigsite);
}

void AMinigame::EndMinigame()
{
    if (OwningDigsite) {
        OwningDigsite->ResetDigSite();
    }
}

void AMinigame::MC_UpdateOtherPlayerPieces_Implementation(const TArray<int>& piecesRemaining, const bool wasCalledByPlayer1)
{
    if (widget)
    {
        widget->SetOtherPlayersPiecesFromServer(piecesRemaining, wasCalledByPlayer1);
    }
}

void AMinigame::MC_SyncPressedButtons_Implementation(const TArray<int>& indices)
{
    HiddenButtonIndices = indices;
}

void AMinigame::MC_UpdatePressedButtons_Implementation()
{
    if (widget)
    {
        if (NumPlayers > 1)
        {
            isThisClientsTurn = !isThisClientsTurn;
        }
        widget->SetPressedButtonsFromServer();
    }
}

void AMinigame::MC_UpdateHoveredButtons_Implementation(const TArray<int>& indices)
{
    if (widget)
    {
        widget->SetHoveredButtonsFromServer(indices);
    }
}


