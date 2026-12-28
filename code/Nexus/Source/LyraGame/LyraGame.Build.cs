// 引入 UE 构建工具提供的类型。
using UnrealBuildTool;

// LyraGame 是模块名。ModuleRules 是 UE 提供的模块规则父类。
public class LyraGame : ModuleRules
{
    // 构建工具传入本次目标的只读信息，base(Target) 把它交给父类。
    public LyraGame(ReadOnlyTargetRules Target) : base(Target)
    {
        // 使用 UE 的预编译头策略，减少重复编译常用头文件的工作。
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // 允许从 LyraGame 目录开始查找头文件。
        PublicIncludePaths.Add("LyraGame");

        // 列出公开依赖。角色头文件中使用的父类就来自下面的模块。
        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core", "CoreUObject", "Engine",
            "GameplayTags", "ModularGameplay", "ModularGameplayActors",
            "GameFeatures", "EnhancedInput", "CommonGame"
        });

        // 列出只在模块内部使用的依赖。
        PrivateDependencyModuleNames.AddRange(new[] { "InputCore", "NetCore" });
    }
}
