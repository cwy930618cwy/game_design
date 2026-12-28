# 第 02 课 · 编辑器为什么也要编译游戏代码？

如果还不清楚为什么要写第二个文件，先看[答疑 · 我改完角色，想回 UE 里试一下，哪个文件管这件事？](../答疑/02_有了LyraGame.Target.cs为什么还要LyraEditor.Target.cs.md)

[上一课 · 游戏目标](01_游戏要编译什么_LyraGame.Target.cs.md) · [学习目录](../../../00_学习目录.md) · [文件说明](../Source/LyraEditor.Target.cs.md)

上一课，你在 `LyraGame.Target.cs` 里写了一个方法，叫 `ApplySharedLyraTargetSettings`。今天给它找第二个调用者。

## 1. 这次为什么要新建文件

假设你打开 UE，想在「新建蓝图类」里选中我们写的 `LyraCharacter`。这个角色的 C++ 代码放在 **LyraGame** 模块里。编辑器要认识这个角色，构建编辑器目标时就得把游戏模块也带上。

所以我接着写了 `LyraEditor.Target.cs`，告诉构建工具，编辑器目标需要 **LyraGame** 和 **LyraEditor** 两个项目模块。

## 2. 你现在只新建一个文件

在你的手写项目里，右键第一课文件所在的 **Source** 文件夹，选择「新建 → 文件」，输入 `LyraEditor.Target.cs`。

```text
学习仿照lyra项目/
└── Source/
    ├── LyraGame.Target.cs      上次写好了，今天保留
    └── LyraEditor.Target.cs    今天手写这个
```

## 3. 照着写一遍

```csharp
// 引入 UE 构建工具提供的类型。
using UnrealBuildTool;

// 声明编辑器目标。和游戏目标一样，它也继承 TargetRules。
public class LyraEditorTarget : TargetRules
{
    // 构建工具传入平台和配置，base(Target) 把这些信息交给父类。
    public LyraEditorTarget(TargetInfo Target) : base(Target)
    {
        // 这次构建的是编辑器目标。
        Type = TargetType.Editor;

        // 把游戏代码和编辑器扩展同时加入本次构建。
        ExtraModuleNames.AddRange(new[] { "LyraGame", "LyraEditor" });

        // 复用第一课写好的方法，把当前编辑器目标传给它。
        LyraGameTarget.ApplySharedLyraTargetSettings(this);
    }
}
```

## 4. 只看和上一课不同的地方

| 看哪里 | 第 01 课 | 第 02 课 |
| --- | --- | --- |
| 类名和构造函数名 | `LyraGameTarget` | `LyraEditorTarget` |
| 构建什么 | `TargetType.Game` | `TargetType.Editor` |
| 加入哪些模块 | `LyraGame` | `LyraGame` 和 `LyraEditor` |

上一课用 `Add` 加一个名字。今天用 `new[] { "LyraGame", "LyraEditor" }` 把两个名字放进一个数组，再用 `AddRange` 一次加入列表。这两个名字都能在 [Nexus.uproject](../../../../../Nexus.uproject) 的 `Modules` 里找到。

## 5. 最后一行怎么连回你写的文件

打开[你手写的第一课](../../../../学习仿照lyra项目/Source/LyraGame.Target.cs)，看第 15 行。把两个文件并排放，就能看到这次传值的过程。

```text
LyraEditor.Target.cs
    LyraGameTarget.ApplySharedLyraTargetSettings(this)
                                                 │
                       this 就是当前的编辑器目标  │
                                                 ↓
LyraGame.Target.cs
    ApplySharedLyraTargetSettings(TargetRules Target)
        Target.DefaultBuildSettings = BuildSettingsVersion.V5
        Target.IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6
```

- **为什么前面写 `LyraGameTarget.`？** 方法定义在这个类里。你上次写了 `static`，所以可以用类名直接调用它。
- **为什么能传 `this`？** 当前对象是 `LyraEditorTarget`，它继承了 `TargetRules`，正好符合方法的参数类型。
- **改的是谁？** 这次方法里的 `Target` 就是传进来的编辑器目标。方法直接修改它的两项设置，返回类型是 `void`，不用接收返回值。

这就是第一课把两项设置单独写成方法的原因。游戏和编辑器各调用一次，公共设置只写一份。

**写到这里就停。** 今天只保存这一个文件，手写目录还没有完整工程，暂时不用编译。下次说“下一步”时，我会先检查这两个文件能否对上。

<details>
<summary>写完再对照源码</summary>

[当前 S01 的 LyraEditor.Target.cs](../../../../../Source/LyraEditor.Target.cs) 和上面的示例逻辑一致。

本机 Lyra 原文件在 `E:\ue5\LyraStarterGame5.6\LyraStarterGame\Source\LyraEditor.Target.cs`。原版用 `new string[]` 明确写出数组元素类型，这里的 `new[]` 会从两个字符串推断出同一类型。原版还包括原生指针成员限制和远程触控插件设置，S01 暂时只练习编辑器目标和公共设置。

</details>

[下一课 · 编译 LyraGame 时，还需要哪些代码？](03_编译游戏模块还需要哪些代码_LyraGame.Build.cs.md)
