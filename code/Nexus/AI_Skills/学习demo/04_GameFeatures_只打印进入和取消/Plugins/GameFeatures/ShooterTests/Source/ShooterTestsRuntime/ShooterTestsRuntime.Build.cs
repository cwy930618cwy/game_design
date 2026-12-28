using UnrealBuildTool;

// 插件只用 C++，GameFeatures 提供激活和停用接口。
public class ShooterTestsRuntime : ModuleRules
{
    // Target 由构建工具传入，表示当前编译目标。构造函数没有返回值。
    public ShooterTestsRuntime(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "GameFeatures" });
    }
}
