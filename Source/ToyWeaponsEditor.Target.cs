using UnrealBuildTool;
public class ToyWeaponsEditorTarget : TargetRules
{
    public ToyWeaponsEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ToyWeapons");
    }
}
