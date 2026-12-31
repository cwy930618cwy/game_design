# Plugins/CommonGame/Source/CommonGame.Build.cs

<!-- S01-STEP-CODE -->

[第 17 课](#s17)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s17"></a>

## 第 17 课 · 角色数据与四个初始化状态

[回到本课](../../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~csharp
using UnrealBuildTool;
// 收纳课程需要的最小公共游戏实例父类。
public class CommonGame : ModuleRules
{
    // 由构建工具提供编译目标。
    public CommonGame(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine" });
    }
}
~~~
