using UnrealBuildTool;

public class ModularGameplayUITests : ModuleRules
{
	public ModularGameplayUITests(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"GameplayTags",
				"UMG",
				"Slate",
				"SlateCore",
				"CommonUI",
				"UIExtension",
				"ModularGameplayUI",
				"ModularGameplayExperiences",
				"ModularGameplayData",
			}
		);
	}
}
