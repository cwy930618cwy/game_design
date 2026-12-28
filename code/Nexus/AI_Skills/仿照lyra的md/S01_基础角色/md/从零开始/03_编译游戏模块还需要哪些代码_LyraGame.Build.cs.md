# 第 03 课 · 编译 LyraGame 时，还需要哪些代码？

[上一课 · 编辑器目标](02_编辑器为什么也要编译游戏代码_LyraEditor.Target.cs.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/LyraGame.Build.cs.md)

打开你手写的 [LyraEditor.Target.cs](../../../../学习仿照lyra项目/Source/LyraEditor.Target.cs)，看第 10 行。你已经把 `"LyraGame"` 加进了要编译的模块列表。

**接下来，UE 要编译 LyraGame 了。它怎么知道 LyraGame 又用到了谁的代码？** 今天写的 `LyraGame.Build.cs` 就负责告诉它这些信息。

## 1. 先看一个角色的例子

在完整工程的 [LyraCharacter.h](../../../../../Source/LyraGame/Character/LyraCharacter.h) 里，有这样一行。先看懂就好，今天不用写 C++。

```cpp
// 我们的角色 ALyraCharacter 继承了现成的父类 AModularCharacter。
class ALyraCharacter : public AModularCharacter
```

这两个类分别住在两个模块里。

```text
LyraGame 模块                       ModularGameplayActors 模块
└── ALyraCharacter  ──── 继承 ────→  AModularCharacter
    我们写的角色                      插件提供的父类
```

既然角色要继承[这个父类](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h)，构建工具就需要知道这两个模块之间的关系。**LyraGame 用到了 ModularGameplayActors，这就叫“依赖”。**

所以，等会儿你会在依赖列表里写下 `"ModularGameplayActors"`。填的是**提供父类的模块名**，不是类名 `AModularCharacter`，也不用填头文件路径。

这两个模块名很像，可以看[两张图分清 ModularGameplay 和 ModularGameplayActors](../答疑/03补充2_ModularGameplay和ModularGameplayActors有什么区别.md)。

## 2. 这次文件放在哪里？

在你的[手写项目](../../../../学习仿照lyra项目/)里，右键 **Source**，新建文件夹 **LyraGame**。再右键这个新文件夹，新建 **LyraGame.Build.cs**。

```text
学习仿照lyra项目/
└── Source/
    ├── LyraGame.Target.cs       第 01 课
    ├── LyraEditor.Target.cs     第 02 课
    └── LyraGame/                今天新建的文件夹
        └── LyraGame.Build.cs    今天只写这个文件
```

前两个文件管整个构建目标，放在 `Source` 下。今天这份规则只管 `LyraGame` 这个模块，所以放进它自己的文件夹。

## 3. 手写这一份代码

先在下面找到 `"ModularGameplayActors"`。其他模块名跟着写一遍就好，今天只要能解释这一个。

```csharp
// 引入 UE 构建工具提供的类型。
using UnrealBuildTool;

// LyraGame 是模块名。ModuleRules 是 UE 提供的模块规则父类。
public class LyraGame : ModuleRules
{
    // 构建工具传入本次目标的只读信息，base(Target) 把它交给父类。
    public LyraGame(ReadOnlyTargetRules Target) : base(Target)
    {
        // 使用 UE 的预编译头策略，减少重复编译常用头文件的工作。
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // 允许从 LyraGame 目录开始查找头文件。
        PublicIncludePaths.Add("LyraGame");

        // 列出公开依赖。角色头文件中使用的父类就来自下面的模块。
        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core", "CoreUObject", "Engine",
            "GameplayTags", "ModularGameplay", "ModularGameplayActors",
            "GameFeatures", "EnhancedInput", "CommonGame"
        });

        // 列出只在模块内部使用的依赖。
        PrivateDependencyModuleNames.AddRange(new[] { "InputCore", "NetCore" });
    }
}
```

## 4. 为什么这次又写了 AddRange？

`AddRange` 还是上一课那个意思，一次加好几个名字。**看它前面的列表名，就知道这些名字要加到哪里。**

| 在哪个文件里 | 往哪个列表加 | 用一句话读出来 |
| --- | --- | --- |
| 第 02 课 `LyraEditor.Target.cs` | `ExtraModuleNames` | 构建编辑器目标时，把 `LyraGame` 带上 |
| 第 03 课 `LyraGame.Build.cs` | `PublicDependencyModuleNames` | 编译 `LyraGame` 时，它需要 `ModularGameplayActors` 提供角色父类 |

为什么父类放在 `Public` 里？因为别人只要读到我们公开的角色声明，就需要知道父类是什么。若某个模块只在内部的 `.cpp` 实现里用到，通常可以放进 `Private` 列表。

<details>
<summary>构造函数里的 Target 又是谁传的？</summary>

构建工具先确定本次目标，再把这次构建的信息交给模块。比如构建编辑器目标时，这里的 `Target` 就描述编辑器那次构建。

- `ReadOnlyTargetRules` 让模块读取目标信息，例如平台和构建配置。
- `Target` 是参数名，构建工具会传值，你不用手动填写。
- `base(Target)` 把这份信息交给父类 `ModuleRules`。构造函数没有返回值。

</details>

**写到这里就停。** 今天只保存这一个文件，手写项目暂时不用编译。对照一下文件名 `LyraGame.Build.cs`、类名 `LyraGame` 和上节课写的 `"LyraGame"`，三处应该完全对应。

<details>
<summary>写完再对照当前工程和 Lyra 原版</summary>

本课与 [S01 的 LyraGame.Build.cs](../../../../../Source/LyraGame/LyraGame.Build.cs) 使用相同的模块列表，只把长行拆开，方便手写。

本机 Lyra 原文件在 `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraGame\LyraGame.Build.cs`。原版涉及更多系统。S01 沿用它的模块名和目录，缩小了依赖范围。原版把 `EnhancedInput` 和 `CommonGame` 放在私有依赖里，当前 S01 将它们列为公开依赖。手写练习以本课的 S01 版本为准。

</details>

[下一课 · UE 怎么找到游戏主模块？](04_UE怎么找到游戏主模块_LyraGameModule.cpp.md)
