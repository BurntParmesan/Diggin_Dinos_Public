// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	1-27-2025: Initial creation - FT

#pragma once
namespace DinoConstants {

	//movement constants
	constexpr float MinWalkSpeed = 300.0f;
	constexpr float MaxWalkSpeed = 400.0f;
	constexpr float MaxRunSpeed = 800.0f;
	constexpr float JumpHeight = 50.0f;

	//camera constants
	constexpr float DefaultCamDistance = 200.0f;
	constexpr float CamAdjustmentRate = 10.0f;
	constexpr float CamMinDistance = 50.0f;
	constexpr float CamMaxDistance = 500.0f;
}
