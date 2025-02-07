// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

namespace GameConstants
{
	//Dig Site Constants
	constexpr int BeachNumDigSites = 1;
	constexpr int FieldNumDigSites = 1;
	constexpr int MountainNumDigSites = 1;
	constexpr int JungleNumDigSites = 1;

	const TArray<FVector> BeachDigSiteLocations =
	{	{1000,0,100},
		{456,1000,100},
		{704,612,100}
	};

	const TArray<FVector> FieldDigSiteLocations =
	{	{923,2345,100},
		{623,436,100},
		{1923,852,100}
	};

	const TArray<FVector> MountainDigSiteLocations =
	{	{-1245,243,100},
		{-543,-584,100}
	};

	const TArray<FVector> JungleDigSiteLocations =
	{	{1234,-854,100},
		{-1873,24,100}
	};

	constexpr float DigSiteInteractDistance = 60.0f;
	constexpr float DigSiteMinDetectionDistance = 500.0f;

	//Mini Game Constants
	constexpr int NumMiniGameRows = 9;
	constexpr int NumMiniGameColumns = 9;
	constexpr int NumInitialMiniGamePieces = 10;
	constexpr int NumMiniGamePieceTypes = 6;
}