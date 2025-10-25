// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Project_ITT : ModuleRules
{
	public Project_ITT(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] 
		{
			"Core", "CoreUObject",
			"Engine",
			"InputCore", "EnhancedInput",
			"GameplayTags", "GameplayAbilities", "GameplayTasks", 
			"AnimGraphRuntime","ModularGameplay",
			"Niagara"
		});
	}
}
