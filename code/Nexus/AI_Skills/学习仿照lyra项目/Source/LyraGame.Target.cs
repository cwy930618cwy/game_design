using UnrealBuildTool;

// 游戏目标由构建工具发现
public class LyraGameTarget : TargetRules
{
    // Target 提供当前平台和构建配置。
    public LyraGameTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		ExtraModuleNames.Add("LyraGame");
        ApplySharedLyraTargetSettings(this);
	}

    // 游戏和编辑器共用一套
    internal static void ApplySharedLyraTargetSettings(TargetRules Target)
	{
		Target.DefaultBuildSettings = BuildSettingsVersion.V5;
		Target.IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
	}
}