# 插件的编译依赖

[回到第 06 课](../../../../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../../../../课堂记录/00_课堂目录.md)

**文件位置**　`Plugins/ModularGameplayActors/Source/ModularGameplayActors/ModularGameplayActors.Build.cs`

这份规则供 UnrealBuildTool 读取。公开的父类继承 ACharacter，因此它的基础依赖写进公开列表。

```csharp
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
```

组件管理器仅在 ModularCharacter.cpp 使用，所以 ModularGameplay 放在私有列表。这里写的是模块名，插件的启用由 .uplugin 处理。

[下载本课配套源码](../../../../课堂记录/配套/06_ModularGameplayActors.zip)

