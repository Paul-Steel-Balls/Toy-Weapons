using UnrealBuildTool;
public class ToyWeapons : ModuleRules
{
    public ToyWeapons(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "AudioMixer" });
    }
}
