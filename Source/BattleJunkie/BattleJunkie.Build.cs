// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class BattleJunkie : ModuleRules
{
	public BattleJunkie(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"AnimGraphRuntime",
			"MotionWarping",
			"UMG",
			"SlateCore",
		});

		PublicIncludePaths.AddRange(new string[] {
			"BattleJunkie",
			"BattleJunkie/Variant_Platforming",
			"BattleJunkie/Variant_Platforming/Animation",
			"BattleJunkie/Variant_Combat",
			"BattleJunkie/Variant_Combat/AI",
			"BattleJunkie/Variant_Combat/Animation",
			"BattleJunkie/Variant_Combat/Gameplay",
			"BattleJunkie/Variant_Combat/Interfaces",
			"BattleJunkie/Variant_Combat/UI",
			"BattleJunkie/Variant_SideScrolling",
			"BattleJunkie/Variant_SideScrolling/AI",
			"BattleJunkie/Variant_SideScrolling/Gameplay",
			"BattleJunkie/Variant_SideScrolling/Interfaces",
			"BattleJunkie/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
