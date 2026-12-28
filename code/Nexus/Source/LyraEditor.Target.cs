using UnrealBuildTool;

// 编辑器目标同时加载游戏代码和编辑器扩展。
public class LyraEditorTarget : TargetRules
{
	// Target 由构建工具传入，公共配置只在游戏目标中定义一次。
	public LyraEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		ExtraModuleNames.AddRange(new[] { "LyraGame", "LyraEditor" });
		LyraGameTarget.ApplySharedLyraTargetSettings(this);
	}
}
