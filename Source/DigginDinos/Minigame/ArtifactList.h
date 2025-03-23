// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log:
//	3-5-2025: Initial creation - QS

#pragma once

UENUM(BlueprintType)
enum class EArtifactType : uint8
{
	Skull			UMETA(DisplayName = "Skull"),
	Shoe			UMETA(DisplayName = "Shoe"),
	Screw			UMETA(DisplayName = "Screw"),
	Flower			UMETA(DisplayName = "Flower"),
	Fern			UMETA(DisplayName = "Fern"),
	Claw1			UMETA(DisplayName = "Claw1"),
	Claw2			UMETA(DisplayName = "Claw2"),
	Claw3			UMETA(DisplayName = "Claw3"),
	Bottle			UMETA(DisplayName = "Bottle"),
	Dragonfly		UMETA(DisplayName = "Dragonfly"),
	Acorn			UMETA(DisplayName = "Acorn"),
	Coin			UMETA(DisplayName = "Coin"),
	Shell			UMETA(DisplayName = "Shell"),
	Amber			UMETA(DisplayName = "Amber"),
	Meteor			UMETA(DisplayName = "Meteor"),
	Emerald			UMETA(DisplayName = "Emerald"),
	ArrowHead		UMETA(DisplayName = "ArrowHead"),
	Fish1			UMETA(DisplayName = "Fish1"),
	Fish2			UMETA(DisplayName = "Fish2"),
	Banana			UMETA(DisplayName = "Banana")
};

namespace ArtifactList
{

	class Artifact
	{
	public:
		FString Name;
		FString FlavourText;
		EArtifactType Type;
		int CoinValue;
		TArray<FVector2D> RelativeCoords;
		//TODO add image filepath after assets are done
	};

	//Artifacts
	const Artifact Skull{ FString(TEXT("Skull")), FString(TEXT("")), EArtifactType::Skull, 5, TArray<FVector2D>{{-1,1}, {0,1}, {1,1}, {-1,0}, {0,0}, {1,0}, {-1,-1}, {0,-1}, {1,-1}}};
	const Artifact Shoe{ FString(TEXT("Shoe")), FString(TEXT("")), EArtifactType::Shoe, 5, TArray<FVector2D>{{-1,0}, {0,0}, {0,1}} };
	const Artifact Screw{ FString(TEXT("Screw")), FString(TEXT("")), EArtifactType::Screw, 5, TArray<FVector2D>{{-1,0}, {0,0}} };
	const Artifact Flower{ FString(TEXT("Flower")), FString(TEXT("")), EArtifactType::Flower, 5, TArray<FVector2D>{{-1, 1}, { 0,1 }, { -1,0 }, { 0,0 }} };
	const Artifact Fern{ FString(TEXT("Fern")), FString(TEXT("")),EArtifactType::Fern, 5, TArray<FVector2D>{{-1, 1}, { 0,1 }, { -1,0 }, { 0,0 }} };
	const Artifact Claw1{ FString(TEXT("Claw Fossil #1")), FString(TEXT("")), EArtifactType::Claw1, 5, TArray<FVector2D>{{0, 1}, { 0,-1 }, { 0,0 }} };
	const Artifact Claw2{ FString(TEXT("Claw Fossil #2")), FString(TEXT("")), EArtifactType::Claw2, 5, TArray<FVector2D>{{0, 1}, { 0,-1 }, { 0,0 }} };
	const Artifact Claw3{ FString(TEXT("Claw Fossil #3")), FString(TEXT("")), EArtifactType::Claw3, 5, TArray<FVector2D>{{0, 1}, { 0,-1 }, { 0,0 }} };
	const Artifact Bottle{ FString(TEXT("Message in a Bottle")), FString(TEXT("")), EArtifactType::Bottle, 5, TArray<FVector2D>{{0, 1}, { 0,-1 }, { 0,0 }} };
	const Artifact Dragonfly{ FString(TEXT("Dragonfly")), FString(TEXT("")), EArtifactType::Dragonfly, 5, TArray<FVector2D>{{-1, 0}, { 1,0 }, { 0,-1 }, { 0,0 }} };
	const Artifact Acorn{ FString(TEXT("Acorn")), FString(TEXT("")), EArtifactType::Acorn, 5, TArray<FVector2D>{{ 0,0 }} };
	const Artifact Coin{ FString(TEXT("Coin")), FString(TEXT("")), EArtifactType::Coin, 5, TArray<FVector2D>{{ 0,0 }} };
	const Artifact Shell{ FString(TEXT("Shell")), FString(TEXT("")), EArtifactType::Shell, 5, TArray<FVector2D>{{ 0,0 }} };
	const Artifact Amber{ FString(TEXT("Amber")), FString(TEXT("")), EArtifactType::Amber, 5, TArray<FVector2D>{{ 0,0 }} };
	const Artifact Meteor{ FString(TEXT("Meteor")), FString(TEXT("Meteor Happened")), EArtifactType::Meteor, 5, TArray<FVector2D>{{-1,1}, {0,1}, {1,1}, {-1,0}, {0,0}, {1,0}} };
	const Artifact Emerald{ FString(TEXT("Emerald")), FString(TEXT("")), EArtifactType::Emerald, 5, TArray<FVector2D>{{-1,1}, {0,1}, {1,1}, {-1,0}, {0,0}, {1,0}} };
	const Artifact ArrowHead{ FString(TEXT("Arrow Head")), FString(TEXT("")), EArtifactType::ArrowHead, 5, TArray<FVector2D>{{-1,1}, {0,1}, {-1,0}, {0,0}, {-1,-1}, {0,-1}} };
	const Artifact Fish1{ FString(TEXT("Fish Fossil #1")), FString(TEXT("")), EArtifactType::Fish1, 5, TArray<FVector2D>{{0, 1}, { 0,0 }} };
	const Artifact Fish2{ FString(TEXT("Fish Fossil #2")), FString(TEXT("")), EArtifactType::Fish2, 5, TArray<FVector2D>{{0, 1}, { 0,0 }} };
	const Artifact Banana{ FString(TEXT("Fossilized Banana")), FString(TEXT("")), EArtifactType::Banana, 5, TArray<FVector2D>{{1,0}, {0,0}, {0,1}} };

	const TMap<EArtifactType, Artifact> ArtifactList =
	{
		{EArtifactType::Skull, Skull},
		{EArtifactType::Shoe, Shoe},
		{EArtifactType::Screw, Screw},
		{EArtifactType::Flower, Flower},
		{EArtifactType::Fern, Fern},
		{EArtifactType::Claw1, Claw1},
		{EArtifactType::Claw2, Claw2},
		{EArtifactType::Claw3, Claw3},
		{EArtifactType::Bottle, Bottle},
		{EArtifactType::Dragonfly, Dragonfly},
		{EArtifactType::Acorn, Acorn},
		{EArtifactType::Coin, Coin},
		{EArtifactType::Shell, Shell},
		{EArtifactType::Amber, Amber},
		{EArtifactType::Meteor, Meteor},
		{EArtifactType::Emerald, Emerald},
		{EArtifactType::ArrowHead, ArrowHead},
		{EArtifactType::Fish1, Fish1},
		{EArtifactType::Fish2, Fish2},
		{EArtifactType::Banana, Banana}
	};

	//Drop Tables
	const TArray<Artifact> TrashTable =
	{
		Shoe,
		Screw
	};

	const TArray<Artifact> FieldTable =
	{
		Skull,
		Flower,
		Claw1,
		Acorn,
		Dragonfly
	};

	const TArray<Artifact> JungleTable =
	{
		Skull,
		Fern,
		Claw2,
		Meteor,
		Banana
	};

	const TArray<Artifact> MountainTable =
	{
		Skull,
		Amber,
		Claw3,
		Emerald,
		ArrowHead
	};

	const TArray<Artifact> BeachTable =
	{
		Skull,
		Shell,
		Fish1,
		Fish2,
		Bottle
	};

}