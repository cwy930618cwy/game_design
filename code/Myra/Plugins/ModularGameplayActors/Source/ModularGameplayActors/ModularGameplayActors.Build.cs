using UnrealBuildTool;

// UE 构建工具用它确定这个插件需要哪些模块。
public class ModularGameplayActors : ModuleRules
{
    // Target 由构建工具提供，代表本次编译的目标。
    public ModularGameplayActors(ReadOnlyTargetRules Target) : base(Target)
    {
        // 使用 UE 的共享预编译头。
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        // 公开的角色头文件依赖引擎基础类型和 ACharacter。
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine" });
        // 只有插件的实现文件使用组件管理器。
        PrivateDependencyModuleNames.Add("ModularGameplay");
    }
}
