# 主模块为什么能找到角色父类

[回到第 06 课](../../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../../课堂记录/00_课堂目录.md)

**文件位置**　`Source/Myra/Myra.Build.cs`

第 06 课只需在向导生成的构造函数中追加一条 PublicDependencyModuleNames.Add。保留原有依赖和其他自定义内容。

```csharp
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

        // LyraCharacter.h 继承这个模块公开的 AModularCharacter。
        PublicDependencyModuleNames.Add("ModularGameplayActors");
    }
}
```

这是临时工程验证过的完整示例。模块的公开角色声明引用 ModularCharacter.h，需要能找到提供该头文件的模块。

[Myra 项目描述](../../Myra.uproject.md)

<!-- S01-STEP-CODE -->

[第 09 课](#s09) · [第 15 课](#s15) · [第 17 课](#s17)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s09"></a>

## 第 09 课 · 移动组件和胶囊碰撞

[回到本课](../../课堂记录/S01_从空白到角色移动/09_移动组件和胶囊碰撞.md) · [总入口](../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~csharp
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
    }
}
~~~

<a id="s15"></a>

## 第 15 课 · 用标签找到输入动作

[回到本课](../../课堂记录/S01_从空白到角色移动/15_用标签找到输入动作.md) · [总入口](../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~csharp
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
    }
}
~~~

<a id="s17"></a>

## 第 17 课 · 角色数据与四个初始化状态

[回到本课](../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md) · [总入口](../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~csharp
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
~~~
