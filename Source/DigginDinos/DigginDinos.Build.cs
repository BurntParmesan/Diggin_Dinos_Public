// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class DigginDinos : ModuleRules
{
	public DigginDinos(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "SlateCore","OnlineSubsystem", "OnlineSubsystemNull", "OnlineSubsystemUtils","AdvancedSessions", "AdvancedSteamSessions", "Niagara" });

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		PublicIncludePaths.AddRange(new string[] { "DigginDinos/CharacterCustomization", "DigginDinos/Digsites", "DigginDinos/DinoCharacter", "DigginDinos/GameModes", "DigginDinos/Minigame", "DigginDinos/MiniMap", 
			"DigginDinos/Phone", "DigginDinos/Phone/ArtifactApp", "DigginDinos/Phone/BoneMeterApp", "DigginDinos/Phone/ClosetApp", "DigginDinos/Phone/SettingsApp", "DigginDinos/UI", "DigginDinos/Chat","DigginDinos/MainMenu" });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
