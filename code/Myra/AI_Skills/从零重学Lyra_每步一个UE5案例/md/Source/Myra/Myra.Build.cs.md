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

