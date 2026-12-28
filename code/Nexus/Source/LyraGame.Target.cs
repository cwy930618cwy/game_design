using UnrealBuildTool;

// 游戏目标由构建工具发现，主模块沿用 LyraGame。
public class LyraGameTarget : TargetRules
{
	// Target 提供当前平台和构建配置。
	public LyraGameTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		ExtraModuleNames.Add("LyraGame");
		ApplySharedLyraTargetSettings(this);
	}

	// 游戏和编辑器共用同一套 UE 5.6 构建与头文件顺序设置。
	internal static void ApplySharedLyraTargetSettings(TargetRules Target)
	{
		Target.DefaultBuildSettings = BuildSettingsVersion.V5;
		Target.IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
	}
}
