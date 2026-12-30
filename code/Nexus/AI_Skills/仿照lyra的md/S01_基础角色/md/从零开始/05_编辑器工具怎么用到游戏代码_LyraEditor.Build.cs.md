# 第 05 课 · 编辑器工具怎么用到游戏代码？

[上一课 · LyraGameModule.cpp](04_UE怎么找到游戏主模块_LyraGameModule.cpp.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraEditor/LyraEditor.Build.cs.md)

先看你在 [第 02 课第 10 行](../../../../学习仿照lyra项目/Source/LyraEditor.Target.cs#L10) 写过的两个名字。

```csharp
// 构建编辑器时，把这两个项目模块都编进去。
ExtraModuleNames.AddRange(new[] { "LyraGame", "LyraEditor" });
```

前两课写的是左边的 `LyraGame`。今天轮到右边的 `LyraEditor`。**它是 Lyra 给 UE 编辑器加工具的地方。** 比如，Lyra 在「运行」按钮旁边加了一个能快速打开常用地图的下拉菜单。

## 1. 先看一次点击，弄懂为什么要写依赖

想象你在**原版 Lyra** 里，还没点「运行」。你展开工具栏的 **Common Maps（常用地图）**，选中 `L_LyraFrontEnd`。菜单怎么知道有这张地图？选完又是谁打开它？

```text
你展开 Common Maps
        │
        ▼
LyraEditor 的菜单代码
        ├── 去 LyraGame 读 CommonEditorMaps，知道列表里有哪些地图
        │
        └── 你选中 L_LyraFrontEnd 后，请 UE 编辑器打开这张地图
```

这就解释了今天最重要的两个名字。**写菜单的是 LyraEditor，提供地图列表的是 LyraGame。** 菜单还要用 UE 提供的编辑器接口，所以它也依赖 `UnrealEd`。

| 你在哪儿写 | 这行告诉构建工具什么 |
| --- | --- |
| 第 02 课 · `LyraEditor.Target.cs` 的 `ExtraModuleNames` | 这次构建包含哪两个项目模块？`LyraGame` 和 `LyraEditor`。 |
| 今天 · `LyraEditor.Build.cs` 的 `PublicDependencyModuleNames` | 编译 `LyraEditor` 时要用谁的代码？其中有 `LyraGame` 和 `UnrealEd`。 |

**把两个名字并排写，没说谁用谁。** 所以今天要在使用方 `LyraEditor` 里声明依赖。第 03 课的 `LyraGame.Build.cs` 保持原样，角色走路时用不到这个编辑器菜单。

## 2. 只新建一个文件

1. 在代码编辑器里打开手写项目的 [Source 文件夹](../../../../学习仿照lyra项目/Source/)。
2. 右键 `Source` → 新建文件夹，输入 `LyraEditor`。它和 `LyraGame` 平级。
3. 右键新建的 `LyraEditor` 文件夹 → 新建文件，输入 `LyraEditor.Build.cs`。已有的 `LyraEditor.Target.cs` 留在原处。

```text
学习仿照lyra项目/Source/
├── LyraGame.Target.cs
├── LyraEditor.Target.cs          第 02 课，里面写了两个模块名
├── LyraGame/
│   ├── LyraGame.Build.cs         第 03 课，游戏模块依赖谁
│   └── LyraGameModule.cpp        第 04 课，游戏模块入口
└── LyraEditor/
    └── LyraEditor.Build.cs       第 05 课，编辑器模块依赖谁
```

## 3. 在新文件里写这些

```csharp
// 引入 UE 构建工具提供的 ModuleRules 等类型。
using UnrealBuildTool;

// 给第 02 课写的 "LyraEditor" 模块定义编译规则。
public class LyraEditor : ModuleRules
{
    // 构建工具创建规则对象时调用这个构造函数。
    // 入参 Target 由构建工具传入，包含这次构建的平台和配置。
    // base(Target) 把同一份信息交给父类。没有出参，也不用写返回值。
    public LyraEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        // 和第 03 课一样，使用 UE 的显式或共享预编译头策略。
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // 把 LyraEditor 目录加入公开的头文件搜索路径。
        PublicIncludePaths.Add("LyraEditor");

        // 给 LyraEditor 声明公开依赖。AddRange 一次加入下面这组模块名。
        PublicDependencyModuleNames.AddRange(new[]
        {
            // UE 的基础类型、对象系统和引擎功能。
            "Core", "CoreUObject", "Engine",

            // UE 提供的编辑器功能。
            "UnrealEd",

            // 第 03 课写过的游戏模块。原版的地图列表就定义在这里。
            "LyraGame"
        });
    }
}
```

读最后的 `"LyraGame"` 时，把它和最上面的 `class LyraEditor` 连起来读一遍。

```text
class LyraEditor                 谁要用？   LyraEditor
       │
       └── 依赖列表里的 "LyraGame"  用谁的？   LyraGame
```

**写完保存就停。** 当前 S01 只搭了编辑器模块的基础结构，还没实现常用地图菜单。这一步不用打开 UE，也不会多出按钮或可搜索的角色类。

<details>
<summary>想亲眼看看原版是怎么读列表、打开地图的？点这里，下面不用抄</summary>

1. **地图名从哪来？** [原版配置第 26 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultEditorPerProjectUserSettings.ini#L26) 把 `L_LyraFrontEnd` 加入常用地图列表。[LyraGame 里的 LyraDeveloperSettings.h 第 91 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Development/LyraDeveloperSettings.h#L91) 定义了存放这些地图路径的 `CommonEditorMaps`。
2. **谁读这个列表？** [LyraEditor.cpp 第 7 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraEditor/LyraEditor.cpp#L7) 引入上面的头文件。[第 120 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraEditor/LyraEditor.cpp#L120) 遍历列表，给每张有效地图创建一个菜单项。
3. **点击后谁接手？** [第 133 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraEditor/LyraEditor.cpp#L133) 把这一项的地图路径交给点击回调。[第 103～107 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraEditor/LyraEditor.cpp#L103) 的 `OpenCommonMap_Clicked` 接到路径 `MapPath`，再调用 `OpenEditorForAsset(MapPath)` 打开地图。

[本课 S01 版本](../../../../../Source/LyraEditor/LyraEditor.Build.cs#L11) 保留了五个公开依赖。[原版 LyraEditor.Build.cs](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraEditor/LyraEditor.Build.cs#L22) 还包含 `ToolMenus` 等模块。真正做菜单时还需要这些依赖和对应的 C++ 实现。

</details>

[下一课 · UE 怎么启动编辑器模块？](06_UE怎么启动编辑器模块_LyraEditor.cpp.md)
