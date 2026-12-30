# 游戏构建目标

[回到第 06 课](../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../课堂记录/00_课堂目录.md)

**文件位置**　`Source/Myra.Target.cs`

游戏目标指定构建游戏应用时包含 Myra 模块。

```csharp
using UnrealBuildTool;

// UE 构建工具读取此目标，确定要生成的程序类型。
public class MyraTarget : TargetRules
{
    // Target 由 UE 提供，包含平台和构建配置。
    public MyraTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
        ExtraModuleNames.Add("Myra");
    }
}
```

下方列出临时工程采用的参考设置。向导生成的版本可能省略 IncludeOrderVersion 等行，本课保留其原值。编辑器要编译 MyraEditor。

[Myra 项目描述](../Myra.uproject.md)

