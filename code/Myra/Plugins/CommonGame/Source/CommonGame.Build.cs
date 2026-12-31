using UnrealBuildTool;
// 收纳课程需要的最小公共游戏实例父类。
public class CommonGame : ModuleRules
{
    // 由构建工具提供编译目标。
    public CommonGame(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine" });
    }
}
