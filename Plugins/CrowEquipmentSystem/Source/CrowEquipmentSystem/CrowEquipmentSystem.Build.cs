// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CrowEquipmentSystem : ModuleRules
{
	public CrowEquipmentSystem(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"GameplayTags", 
				"EnhancedInput"
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"CoreUObject",
				"Engine",
				"DeveloperSettings"
			}
		);
	}
}
