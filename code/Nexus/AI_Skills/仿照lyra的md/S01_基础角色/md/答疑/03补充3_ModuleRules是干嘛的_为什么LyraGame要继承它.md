# 为什么要写 `public class LyraGame : ModuleRules`？

打开 [LyraGame.Build.cs 第 5 行](../../../../../Source/LyraGame/LyraGame.Build.cs#L5)，先把这句 C# 读成一句中文。

```csharp
// 定义一个叫 LyraGame 的公开类，继承 UE 提供的模块构建规则。
public class LyraGame : ModuleRules
```

**`ModuleRules` 规定一个模块可以填哪些构建信息，`LyraGame` 负责填我们这个模块的具体内容。** 编译项目时，UE 的构建工具（UBT）会读取这些信息。

| 代码 | 怎么读 |
|---|---|
| `public` | 这个类是公开的，其他代码也可以访问它。 |
| `class` | 接下来要定义一个类。 |
| `LyraGame` | 我们给这个规则类起的名字，和模块名一致。 |
| `:` | 在这行里读作“继承自”。 |
| `ModuleRules` | UE 写好的父类，里面定义了依赖列表、头文件搜索路径等构建设置。 |

## 1. 继承之后，我具体得到了什么？

看 [同一个文件里的依赖列表](../../../../../Source/LyraGame/LyraGame.Build.cs#L17)。为了看清楚，下面只保留其中一个模块名。

```csharp
// 把角色父类所在的模块加入公开依赖列表。
PublicDependencyModuleNames.AddRange(new[] { "ModularGameplayActors" });
```

你在 `LyraGame` 里从来没写过“创建一个叫 `PublicDependencyModuleNames` 的列表”。**那这个列表是哪来的？**

打开 UE 5.6 的 [ModuleRules.cs 第 1273 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Programs/UnrealBuildTool/Configuration/ModuleRules.cs#L1273)，父类里已经写好了这一行。

```csharp
// 创建一个空的字符串列表，专门存放公开依赖的模块名。
public List<string> PublicDependencyModuleNames = new();
```

```text
ModuleRules（UE 写的父类）
│   定义了一个列表 PublicDependencyModuleNames
│
└── LyraGame（我们写的子类）
    │   继承了这个列表，可以直接用
    └── 往里面填 "ModularGameplayActors"
            ↓
        UBT 读到这条依赖，知道编译 LyraGame 时需要用到这个模块
```

为什么填它？因为我们在 [LyraCharacter.h 第 15 行](../../../../../Source/LyraGame/Character/LyraCharacter.h#L15) 里继承了 `AModularCharacter`，这个角色父类就来自 `ModularGameplayActors` 模块。

## 2. 如果把 `: ModuleRules` 删掉呢？

会遇到两个问题。

1. **我们写的代码用不了父类的设置了。** 比如 `PublicDependencyModuleNames` 没有在 `LyraGame` 里声明，失去继承关系后，C# 编译器就找不到它了。
2. **UBT 也认不出这是一份模块规则。** 哪怕自己再写一个同名列表，普通 C# 类依然不符合 UBT 对模块规则类型的要求。

文件开头的 `using UnrealBuildTool;` 只让你能把 `UnrealBuildTool.ModuleRules` 简写成 `ModuleRules`。建立继承关系靠的是类名后面的 `: ModuleRules`。

## 3. 下一行的 `: base(Target)` 又是谁调用谁？

```csharp
// ① 声明继承关系。LyraGame 是一份模块规则。
public class LyraGame : ModuleRules
{
    // ② UBT 创建规则对象时传入 Target，先用它调用父类的构造函数。
    public LyraGame(ReadOnlyTargetRules Target) : base(Target)
    {
        // ③ 父类初始化完成后，填写 LyraGame 自己的依赖。这里只演示一项。
        PublicDependencyModuleNames.Add("ModularGameplayActors");
    }
}
```

假设你这次选择编译 `LyraEditor`。UBT 会把这次构建的目标类型、平台等信息放在 `Target` 里传进来。你不用手动传参。父类的 [构造函数](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Programs/UnrealBuildTool/Configuration/ModuleRules.cs#L1584) 会把这份信息存下来。

这里用 `Add` 加一个名字。项目原文用 `AddRange` 一次加多个名字，两处填的是同一个列表。

## 4. 和前两课串起来看

```text
编译 LyraEditor
    ↓
LyraEditor.Target.cs  这次要编译哪些项目模块？
    ├── LyraEditor
    └── LyraGame
            ↓
        LyraGame.Build.cs  编译 LyraGame 又需要谁？
            └── ModularGameplayActors 等模块
```

记住两个问题就够了。[`TargetRules`](../../../../../Source/LyraEditor.Target.cs) 管“这次要编译哪些模块”，[`ModuleRules`](../../../../../Source/LyraGame/LyraGame.Build.cs) 管“其中这个模块要怎么编译”。这两份规则都在构建项目时使用，游戏里生成角色时不会再执行这段 C#。
