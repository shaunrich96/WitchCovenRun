using UnrealBuildTool;

public class WitchCovenRun : ModuleRules
{
    public WitchCovenRun(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "UMG",
            "Slate",
            "SlateCore",
            "Paper2D",
            "NavigationSystem",
            "AIModule",
            "GameplayAbilities",
            "GameplayTags",
            "GameplayTasks",
            "Json",
            "JsonUtilities",
            "Http"
        });

        PrivateDependencyModuleNames.AddRange(new string[] {
            "RenderCore",
            "RHI",
            "Projects"
        });

        // Unreal Engine 5.9+ specific settings
        if (Target.Version.MajorVersion >= 5 && Target.Version.MinorVersion >= 9)
        {
            // UE 5.9+ may have additional modules or API changes
            PublicDefinitions.Add("UE_5_9_OR_LATER=1");
        }

        // Mobile optimizations
        if (Target.Platform == UnrealTargetPlatform.Android || Target.Platform == UnrealTargetPlatform.IOS)
        {
            PublicDefinitions.Add("WITCH_COVEN_MOBILE=1");
            // Disable heavy features for mobile
            bUseUnityBuild = true;
            bUsePCHFiles = true;
        }

        // Include paths
        PublicIncludePaths.AddRange(new string[] {
            ModuleDirectory + "/Public"
        });

        PrivateIncludePaths.AddRange(new string[] {
            ModuleDirectory + "/Private"
        });
    }
}