using UnrealBuildTool;
public class ToyWeapons : ModuleRules
{
    public ToyWeapons(ReadOnlyTargetRules target) : base(target)
    {
        // UBT caches expanded wildcards in the target receipt. Name each
        // runtime texture so adding a card also invalidates the old receipt.
        for (int index = 0; index <= 20; ++index)
            RuntimeDependencies.Add($"$(ProjectDir)/Content/Illuminations/{index}.png", StagedFileType.UFS);
        foreach (string name in new[] { "Halo", "Sky", "Sun", "Moth", "Nightingale", "Owl" })
            RuntimeDependencies.Add($"$(ProjectDir)/Content/Illuminations/{name}.png", StagedFileType.UFS);
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "AudioMixer", "SlateCore", "Slate", "ProceduralMeshComponent" });
    }
}
