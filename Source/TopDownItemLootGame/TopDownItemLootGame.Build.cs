// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TopDownItemLootGame : ModuleRules
{
	public TopDownItemLootGame(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] { "Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"NavigationSystem", 
			"AIModule", 
			"Niagara", 
			"EnhancedInput",
		    "AIModule",
            "NavigationSystem",
            "UMG",
			"Slate",
			"SlateCore"});
    }
}
