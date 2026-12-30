using UnrealBuildTool;

// CommonGame 模块的构建规则，依赖只包含当前阶段使用的模块。
public class CommonGame : ModuleRules
{
	// 构建工具传入目标平台和配置，根据头文件和实现的实际引用选择依赖。
	public CommonGame(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		// 通用玩家控制器的父类由 ModularGameplayActors 模块提供。
		PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "ModularGameplayActors" });
	}
}
