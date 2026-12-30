# 编辑器构建目标

[回到第 06 课](../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../课堂记录/00_课堂目录.md)

**文件位置**　`Source/MyraEditor.Target.cs`

Build.bat 的第一个参数 MyraEditor 对应这里的类名去掉末尾的 Target。Type 为 Editor，ExtraModuleNames 指明要加载的主游戏模块。

```csharp
using UnrealBuildTool;

// UE 构建工具读取此目标，确定要生成的程序类型。
public class MyraEditorTarget : TargetRules
{
    // Target 由 UE 提供，包含平台和构建配置。
    public MyraEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
        ExtraModuleNames.Add("Myra");
    }
}
```

这是临时构建用的示例。向导生成的文件可能略有差别，本课无需覆盖。开发配置对应命令行 Win64 Development。

[Myra 项目描述](../Myra.uproject.md)

