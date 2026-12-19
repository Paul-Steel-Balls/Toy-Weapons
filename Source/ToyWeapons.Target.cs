using UnrealBuildTool;
public class ToyWeaponsTarget : TargetRules
{
    public ToyWeaponsTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ToyWeapons");
    }
}
