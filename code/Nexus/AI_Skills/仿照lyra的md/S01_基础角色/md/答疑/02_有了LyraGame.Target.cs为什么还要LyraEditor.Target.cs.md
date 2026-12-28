# 第 02 课答疑 · 有了 LyraGame.Target.cs，为什么还要 LyraEditor.Target.cs？

**因为同一份角色代码有两个地方要用。** 你开发时，要在 UE 编辑器里看到这个角色、给它建蓝图、按「运行」试一下。玩家拿到打包好的游戏后，也要能操作这个角色。

UE 把“这次要为谁编译”叫作**构建目标**。第一课写了给独立游戏用的目标，第二课补上给编辑器用的目标。

## 假设今天你改了角色的移动代码

你在 Rider 里改完 [LyraCharacter.cpp](../../../../../Source/LyraGame/Character/LyraCharacter.cpp)，想回到 UE 编辑器里试试手感。假设这次你关掉编辑器，在 Rider 里正常构建，再打开工程。

```text
你想在 UE 编辑器里试刚改的角色
                 ↓
在 Rider 里选择 Development Editor，点击构建
                 ↓
UE 构建工具收到目标名 LyraEditor
                 ↓
找到 LyraEditor.Target.cs，按里面的规则编译
                 ↓
重新打开工程，编辑器就能加载编好的角色代码
```

**这个文件就在第四步派上用场。** 你写好一次，以后改十次角色移动，都可以沿用同一份构建规则。新建角色蓝图时，也不用再写一份。

## 为什么第一课的文件不够？

想象你今天只改了一个角色。看你接下来要做什么，就知道该用哪份规则。

| 你接下来要做什么 | 构建工具读哪份目标规则 | 本项目要带上哪些代码 |
| --- | --- | --- |
| 打开 UE 编辑器，继续做蓝图、试角色 | [LyraEditor.Target.cs](../../../../../Source/LyraEditor.Target.cs) | 游戏代码 + 编辑器扩展 |
| 构建给玩家独立运行的游戏 | [LyraGame.Target.cs](../../../../../Source/LyraGame.Target.cs) | 游戏代码 |

**如果只写第一课的文件会怎样？** 当 Rider 要求构建 `LyraEditor` 时，构建工具会找不到这个目标的规则。第一课的文件只定义了名叫 `LyraGame` 的游戏目标。

编辑器已经打开后，你在当前视口点「运行」试玩，通常会直接使用它已经加载的代码。只有构建时才需要用到这份规则。

## 回头再看第二课，先读懂这两行

```csharp
// 告诉构建工具，这份规则用来构建编辑器目标。
Type = TargetType.Editor;

// 把角色所在的游戏模块和本项目的编辑器扩展一起带上。
ExtraModuleNames.AddRange(new[] { "LyraGame", "LyraEditor" });
```

这里最容易绕晕的是，`LyraEditor` 这个名字出现了两次。

- **文件名** `LyraEditor.Target.cs` 里的 `LyraEditor` 是构建目标名。你在 Rider 里构建编辑器版本，就会用到这份规则。
- **引号里的** `"LyraEditor"` 是项目的一组编辑器扩展代码。另一项 `"LyraGame"` 才包含我们写的角色。

<details>
<summary>想亲眼看看编完得到了什么，再点这里</summary>

在完整的 Nexus 工程中，打开 `Binaries\Win64\UnrealEditor.modules`，能看到这两项。DLL 是编译好后供程序加载的代码文件。

| 模块 | 编辑器加载的文件 |
| --- | --- |
| `LyraGame` | `UnrealEditor-LyraGame.dll` |
| `LyraEditor` | `UnrealEditor-LyraEditor.dll` |

你的手写练习目前只写到了构建规则，暂时不用生成这些文件。

</details>

[回到第 02 课](../从零开始/02_编辑器为什么也要编译游戏代码_LyraEditor.Target.cs.md) · [学习目录](../../../00_学习目录.md)
