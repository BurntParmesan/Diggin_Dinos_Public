// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

namespace GameConstants
{
	//Dig Site Constants
	constexpr int BeachNumDigSites = 1;
	constexpr int FieldNumDigSites = 1;
	constexpr int MountainNumDigSites = 1;
	constexpr int JungleNumDigSites = 1;

	// Spawn digsite {1060,-6750,130}

	const TArray<FVector> BeachDigSiteLocations =
	{	{-6030,5850,30},
		{-7060,710,30},
		{-4730,-5530,30},
		{-10,-8370,30},
		{6350,-6910,30},
		{7070,2800,30},
		{1550,6970,30}
	};

	const TArray<FVector> FieldDigSiteLocations =
	{	{-1350,-4640,300},
		{-2960,-1170,300},
		{-3610,2140,300},
		{-2730,5020,300}
	};

	const TArray<FVector> MountainDigSiteLocations =
	{	{1210,-1770,1230},
		{-320,1530,1230},
		{-1560,-570,830},
		{2350,480,890}
	};

	const TArray<FVector> JungleDigSiteLocations =
	{	{3040,-3530,440},
		{4760,-1690,440},
		{1040,2940,440},
		{2780,4020,440}
	};

	constexpr float DigSiteInteractDistance = 150.0f;
	constexpr float DigSiteMinDetectionDistance = 500.0f;

	//Mini Game Constants
	constexpr int NumMiniGameRows = 9;
	constexpr int NumMiniGameColumns = 9;
	constexpr int NumInitialMiniGamePieces = 20; //Right now 2 pieces are being subtracted every turn so this is doubled as a temp fix
	constexpr int NumMiniGamePieceTypes = 6;
	constexpr int MaxCoinsPerMinigame = 5;

	//GameMode Constants
	constexpr bool UseSteam = true;
}