// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class StrangerThingsRun : ModuleRules
{
	public StrangerThingsRun(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicIncludePaths.AddRange(
			new string[] {
				"StrangerThingsRun/Public"
			}
		);
				
		PrivateIncludePaths.AddRange(
			new string[] {
				"StrangerThingsRun/Private",
			}
		);

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"InputCore",
				"EnhancedInput",
				"UMG",
				"Slate",
				"SlateCore",
				"AudioMixer",
				"Niagara"
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"RenderCore",
				"RHI",
				"AssetRegistry"
			}
		);

		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
			}
		);
	}
}
