using UnrealBuildTool;

// Myra 主游戏模块的编译依赖。
public class Myra : ModuleRules
{
    // UE 构建工具传入正在编译的目标。
    public Myra(ReadOnlyTargetRules Target) : base(Target)
    {
        // 保留向导的预编译头设置和基础依赖。
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore" });

        // 让不同子目录能用相对模块根目录的路径包含头文件。
        PublicIncludePaths.Add(ModuleDirectory);
        // LyraCharacter.h 继承这个模块公开的 AModularCharacter。
        PublicDependencyModuleNames.Add("ModularGameplayActors");
        // 输入动作和玩法标签由这两个模块提供。
        PublicDependencyModuleNames.AddRange(new[] { "EnhancedInput", "GameplayTags" });
        // 游戏实例和组件的初始化状态接口。
        PublicDependencyModuleNames.AddRange(new[] { "CommonGame", "ModularGameplay" });
    }
}
