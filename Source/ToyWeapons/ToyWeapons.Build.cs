using UnrealBuildTool;
public class ToyWeapons : ModuleRules
{
    public ToyWeapons(ReadOnlyTargetRules target) : base(target)
    {
        RuntimeDependencies.Add("$(ProjectDir)/Content/Illuminations/*.png", StagedFileType.UFS);
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "AudioMixer", "SlateCore", "Slate", "ProceduralMeshComponent" });
    }
}
