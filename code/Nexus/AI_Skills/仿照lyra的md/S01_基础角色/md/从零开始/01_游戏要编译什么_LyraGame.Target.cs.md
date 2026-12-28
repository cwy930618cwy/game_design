# 第 01 课 · 写角色之前，我先告诉 UE 要编译什么

[学习目录](../../../00_学习目录.md) · [LyraGame.Target.cs 文件说明](../Source/LyraGame.Target.cs.md)

**第一步，我先确定角色代码放在哪里，以及编译游戏时，UE 怎么知道要把它编进去。**

## 1. 当时我先做了什么

我先打开本机 Lyra 的 `Source` 目录，看到角色代码放在 `LyraGame/Character` 里。为了让你以后能按相同路径查源码，我备份了旧的 `Source`，再按 Lyra 的名字重建目录。

下面只画这一步用到的部分。项目里已经有这些文件，你跟着打开看就行。

```text
Nexus/
├── Nexus.uproject           原来就有，保留工程名
└── Source/
    ├── LyraGame.Target.cs   今天只读这个文件
    └── LyraGame/            游戏代码所属的模块
        └── Character/       后来写角色代码的位置
```

**为什么先写这个文件？** 假设你已经写好了 `LyraCharacter.cpp`。它在硬盘上有自己的位置。UE 编译游戏时，还要知道这次构建应该包含哪些模块。这里的“模块”可以先理解为一起编译的一组代码。我们的角色属于 `LyraGame` 这一组。

## 2. 打开第一个文件，先看两行

在 Rider 里展开 **Source**，打开 [LyraGame.Target.cs](../../../../../Source/LyraGame.Target.cs)。它和 `LyraGame` 文件夹并排。找到第 9、10 行。

```csharp
// 这份构建规则用来生成游戏。
Type = TargetType.Game;

// 把名叫 LyraGame 的模块加入这次构建。
ExtraModuleNames.Add("LyraGame");
```

第一行回答 **“这次要生成什么？”** 答案是游戏。这里的 `Game` 是 UE 提供的选项。

第二行回答 **“游戏里要包含哪组代码？”** 答案是 `LyraGame`。把这一行拆开看。

| 写法 | 读成大白话 |
| --- | --- |
| `ExtraModuleNames` | UE 已经准备好的模块名称列表 |
| `.Add(...)` | 往这个列表里加一个名字 |
| `"LyraGame"` | 我要加进去的模块名 |

**为什么工程叫 Nexus，这里却填 LyraGame？** 打开 [Nexus.uproject](../../../../../Nexus.uproject)，在 `Modules` 里找到第一项。它的 `Name` 就是 `LyraGame`。这两个地方说的是同一个模块。工程名和模块名可以不同。

## 3. 这两行是谁执行的

把视线往上移，看包住这两行的代码。下面是当前项目的完整逻辑，补上了逐行中文注释。

```csharp
// 让下面的代码能直接使用 UE 构建工具提供的类型。
using UnrealBuildTool;

// 声明游戏的构建规则。冒号右边是 UE 已经写好的父类。
public class LyraGameTarget : TargetRules
{
    // 构建工具创建这份规则时调用这个构造函数，并传入本次构建信息。
    public LyraGameTarget(TargetInfo Target) : base(Target)
    {
        // 要生成游戏。
        Type = TargetType.Game;

        // 游戏要包含 LyraGame 模块。
        ExtraModuleNames.Add("LyraGame");

        // 把当前这份规则交给下面的方法，应用公共设置。
        ApplySharedLyraTargetSettings(this);
    }

    // 游戏和编辑器共用这个方法。它直接修改传入的规则，没有返回值。
    internal static void ApplySharedLyraTargetSettings(TargetRules Target)
    {
        // 使用 UE 提供的第 5 版默认构建设置。
        Target.DefaultBuildSettings = BuildSettingsVersion.V5;

        // 按 UE 5.6 的规则处理 C++ 头文件包含顺序。
        Target.IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
    }
}
```

这个文件的后缀是 `.cs`，用 C# 写。点击构建后，UE 的构建工具 **UnrealBuildTool** 会读取这些规则。你不用在角色蓝图里调用它。

### 最容易看晕的地方，两个 Target 是谁传的？

| 代码 | 值从哪里来 | 里面有什么 |
| --- | --- | --- |
| `TargetInfo Target` | 构建工具在调用构造函数时传入 | 这次要编译的平台和配置，例如 Win64、Development |
| `base(Target)` | 构造函数把刚收到的信息继续传给父类 | 父类用它准备本次构建的基础信息 |
| `TargetRules Target` | 上面的 `ApplySharedLyraTargetSettings(this)` 把 `this` 传进来 | 当前正在填写的这份游戏构建规则 |

你可以把第一个 `Target` 读作“这次构建的信息”，把第二个 `Target` 读作“我要修改的规则”。两个参数碰巧同名，**看前面的类型就能区分**。

## 4. 这一步完成后，得到了什么

```text
构建游戏时
    ↓
读取 LyraGame.Target.cs
    ↓
知道要包含 LyraGame 模块
    ↓
角色代码后来就写在这个模块的 Character 目录里
```

到这里还没有创建角色，也没有模型可以看。今天只记住一句话，**我先在游戏的构建规则里写下了角色代码所属的模块名 `LyraGame`。**

<details>
<summary>想对照原版 Lyra 时再展开</summary>

原文件在 `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame.Target.cs`。

原版用 `AddRange` 一次添加一组名字，这组里只有 `LyraGame`。S01 用 `Add` 直接加这一个名字，结果相同。原版头文件顺序使用 `Latest`，当前工程明确选用 `Unreal5_6`。S01 只保留了这一阶段用到的构建设置。

想查第一个 `Target` 的来源，可以打开本机 UE 5.6 的 `Engine/Source/Programs/UnrealBuildTool/System/RulesAssembly.cs`，搜索 `new TargetInfo(TargetName, Platform, Configuration`。

</details>

[下一课 · 编辑器为什么也要编译游戏代码？](02_编辑器为什么也要编译游戏代码_LyraEditor.Target.cs.md)
