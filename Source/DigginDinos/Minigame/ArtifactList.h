// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log:
//	3-5-2025: Initial creation - QS

#pragma once

namespace ArtifactList
{

	//UCLASS()
	//	class DIGGINDINOS_API AArtifact : public UObject
	//{
	//	GENERATED_BODY()
	//public:
	//	//this is a bandaid solution before we merge
	//	void Init(Artifact in) {
	//		name = in.name;
	//		RelativeCoords = in.RelativeCoords;
	//	};
	//	FString name;
	//	TArray<FVector2D> RelativeCoords;
	//	//TODO add image filepath after assets are done
	//};

	class Artifact
	{
	public:
		FString name;
		TArray<FVector2D> RelativeCoords;
		//TODO add image filepath after assets are done
	};

	//Artifacts
	const Artifact Skull{ FString(TEXT("Skull")), TArray<FVector2D>{{-1,1}, {0,1}, {1,1}, {-1,0}, {0,0}, {1,0}, {-1,-1}, {0,-1}, {1,-1}} };
	const Artifact Shoe{ FString(TEXT("Shoe")), TArray<FVector2D>{{-1,0}, {0,0}, {0,1}} };
	const Artifact Screw{ FString(TEXT("Screw")), TArray<FVector2D>{{-1,0}, {0,0}} };
	const Artifact Flower{ FString(TEXT("Flower")), TArray<FVector2D>{{-1, 1}, { 0,1 }, { -1,0 }, { 0,0 }} };
	const Artifact Fern{ FString(TEXT("Fern")), TArray<FVector2D>{{-1, 1}, { 0,1 }, { -1,0 }, { 0,0 }} };
	const Artifact Claw1{ FString(TEXT("Claw Fossil #1")), TArray<FVector2D>{{0, 1}, { 0,-1 }, { 0,0 }} };
	const Artifact Claw2{ FString(TEXT("Claw Fossil #2")), TArray<FVector2D>{{0, 1}, { 0,-1 }, { 0,0 }} };
	const Artifact Claw3{ FString(TEXT("Claw Fossil #3")), TArray<FVector2D>{{0, 1}, { 0,-1 }, { 0,0 }} };
	const Artifact Bottle{ FString(TEXT("Message in a Bottle")), TArray<FVector2D>{{0, 1}, { 0,-1 }, { 0,0 }} };
	const Artifact Dragonfly{ FString(TEXT("Dragonfly")), TArray<FVector2D>{{-1, 0}, { 1,0 }, { 0,-1 }, { 0,0 }} };
	const Artifact Acorn{ FString(TEXT("Acorn")), TArray<FVector2D>{{ 0,0 }} };
	const Artifact Coin{ FString(TEXT("Coin")), TArray<FVector2D>{{ 0,0 }} };
	const Artifact Shell{ FString(TEXT("Shell")), TArray<FVector2D>{{ 0,0 }} };
	const Artifact Amber{ FString(TEXT("Amber")), TArray<FVector2D>{{ 0,0 }} };
	const Artifact Meteor{ FString(TEXT("Meteor")), TArray<FVector2D>{{-1,1}, {0,1}, {1,1}, {-1,0}, {0,0}, {1,0}} };
	const Artifact Emerald{ FString(TEXT("Emerald")), TArray<FVector2D>{{-1,1}, {0,1}, {1,1}, {-1,0}, {0,0}, {1,0}} };
	const Artifact ArrowHead{ FString(TEXT("Arrow Head")), TArray<FVector2D>{{-1,1}, {0,1}, {-1,0}, {0,0}, {-1,-1}, {0,-1}} };
	const Artifact Fish1{ FString(TEXT("Fish Fossil #1")), TArray<FVector2D>{{0, 1}, { 0,0 }} };
	const Artifact Fish2{ FString(TEXT("Fish Fossil #2")), TArray<FVector2D>{{0, 1}, { 0,0 }} };
	const Artifact Banana{ FString(TEXT("Fossilized Banana")), TArray<FVector2D>{{1,0}, {0,0}, {0,1}} };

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