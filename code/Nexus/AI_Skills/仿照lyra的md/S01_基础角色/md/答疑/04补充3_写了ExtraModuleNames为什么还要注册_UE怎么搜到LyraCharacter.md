# 第 04 课答疑 · 写了 ExtraModuleNames，为什么还要注册？UE 怎么搜到 LyraCharacter？

假设你打开完整的 Nexus 工程，右键内容浏览器，点「蓝图类 → 选择父类 → 所有类」。现在用同一个搜索框，分别搜两个名字。

| 搜什么 | 在这个窗口里会怎样 | 为什么 |
| --- | --- | --- |
| `FLyraGameModule` | 选不到它当父类 | 你第 04 课写的普通 C++ 模块类，负责模块启动。 |
| `LyraCharacter` | 可以选作角色蓝图的父类 | UE 有这个角色类的记录，它也允许蓝图继承。 |

**两个类都编进了同一个 `LyraGame` 模块。** 如果填了 `ExtraModuleNames` 就能让里面所有类都出现在搜索框，这两个类就该都能选。区别在于，构建工具找的是**模块**，这个搜索框找的是**允许蓝图继承的类**。

你的手写目录刚写到第 04 课，还没有 `LyraCharacter.h`。这里用[完整 S01 里的角色](../../../../../Source/LyraGame/Character/LyraCharacter.h#L14)来举例。

[打开高清对照图](04_从编译LyraGame到搜到LyraCharacter.png)

![同一个 LyraGame 模块中的两个类，为什么只有 LyraCharacter 可以当蓝图父类](./04_从编译LyraGame到搜到LyraCharacter.png)

## ① 你写的 AddRange 到底让谁找到了什么？

[LyraEditor.Target.cs 第 10 行](../../../../学习仿照lyra项目/Source/LyraEditor.Target.cs#L10)

```csharp
// 构建 LyraEditor 目标时，把这两个模块都算进去。
ExtraModuleNames.AddRange(new[] { "LyraGame", "LyraEditor" });
```

这时运行的是 **UE 构建工具 UBT**。它读到 `LyraGame`，就去找你第 03 课写的 [LyraGame.Build.cs](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs)，根据规则编译这个模块里的 C++ 源码。

你可以直接看已有的 [Binaries/Win64/UnrealEditor.modules 第 5–6 行](E:/ue5/game_design/code/Nexus/Binaries/Win64/UnrealEditor.modules#L5)。本机这次编辑器构建留下了这样的对应关系。

```text
模块名            编译出来的文件
LyraGame     →    UnrealEditor-LyraGame.dll
LyraEditor   →    UnrealEditor-LyraEditor.dll
```

`.dll` 是编辑器能加载的编译产物。到这里解决了“哪些模块要一起构建”。你没有在 `AddRange` 里写过 `LyraCharacter`，以后加第二个角色也不用把角色名填进去。

## ② 有 DLL 了，为什么还要第 04 课的宏？

假设编辑器现在要加载 `UnrealEditor-LyraGame.dll`。即使已经知道文件在哪里，UE 还需要一个入口来**创建代表这个模块的 C++ 对象**。

这正是 [LyraGameModule.cpp 第 9 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameModule.cpp#L9) 做的事。原来的注释把模块注册和蓝图查找写在了一起。读这行时，用下面这句注释更准确。

```cpp
// 注册 LyraGame 主模块的创建入口，加载时由 UE 创建 FLyraGameModule 对象。
IMPLEMENT_PRIMARY_GAME_MODULE(FLyraGameModule, LyraGame, "LyraGame");
```

```text
打开项目
   ↓ Nexus.uproject 里写着 LyraGame，加载阶段为 Default
UE 模块管理器加载 UnrealEditor-LyraGame.dll
   ↓ 按模块名 LyraGame 找到宏生成的 InitializeLyraGameModule()
执行 new FLyraGameModule()
   ↓
调用这个对象的 StartupModule()
```

**最直接的区别**是只保留 `AddRange`、删掉唯一的注册宏时，构建名单里仍有 `LyraGame`，但这份名字清单没法替 UE 生成 `InitializeLyraGameModule()`。这就是为什么两句都要学。

## ③ 我在搜索框输入 LyraCharacter，UE 到底查哪里？

回到开头的「选择父类」窗口。此时 UE 已经加载了游戏模块。你敲下 `LyraCharacter` 时，它不会逐个打开磁盘上的 `.cpp` 查文字，也不会重新运行 `LyraEditor.Target.cs`。

针对这个原生角色，先找下面两处。

1. **UE 怎么知道有这个类？** [LyraCharacter.h 第 14–17 行](E:/ue5/game_design/code/Nexus/Source/LyraGame/Character/LyraCharacter.h#L14) 使用了 `UCLASS(...)` 和 `GENERATED_BODY()`。构建时 UE 的头文件工具会生成登记这个类所需的 C++ 代码。模块加载后，UE 可以通过一份称为 `UClass` 的记录查询它的名字、父类等信息，这就是这里说的“反射”。
2. **为什么蓝图能继承它？** `ALyraCharacter` 继承了 [AModularCharacter](E:/ue5/game_design/code/Nexus/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h#L9)。上面写有 `Blueprintable`，允许蓝图继承。这个属性可以传给子类，所以你在 `ALyraCharacter` 自己那行没再看到它。

```text
UE 已知的原生类记录
    /Script/LyraGame.LyraCharacter
            └─ 模块名  └─ 类名
                            ↓
选择父类窗口检查能否继承，再匹配你输入的类名
                            ↓
你可以选 LyraCharacter 创建角色蓝图
```

这里的 `/Script/LyraGame` 是原生类所在的脚本包路径。模块注册宏的第三个字符串参数不会把一个普通 C++ 类变成蓝图父类。

## 再换个例子 · 明天往 LyraGame 里加一个敌人角色

假设你已经有 `LyraCharacter`，现在还想添加一个允许蓝图继承的 C++ 敌人角色。它仍然放在 `LyraGame` 模块里。

| 你要做什么 | 要改吗？ |
| --- | --- |
| 往 `ExtraModuleNames` 里加敌人的类名 | 不用。模块名单里已经有 `LyraGame`。 |
| 再写一次 `IMPLEMENT_PRIMARY_GAME_MODULE` | 不用。两个角色共用现有模块入口。 |
| 给新角色声明 UE 能识别、允许蓝图继承的类型 | 要。构建并加载新代码后，搜索框才有新角色可选。 |

所以，**要让搜索框多一个角色，就看角色类的声明。要让编辑器目标多编译一个模块，才回头看目标规则。**

<details>
<summary>想看到 UE 真的在比对你输入的文字？打开这几行</summary>

- [构建名单 · UEBuildTarget.cs 第 4359–4369 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Programs/UnrealBuildTool/Configuration/UEBuildTarget.cs#L4359) 遍历 `ExtraModuleNames`，按名字找到模块并安排构建。
- [加载阶段 · Nexus.uproject 第 8–10 行](E:/ue5/game_design/code/Nexus/Nexus.uproject#L8) 列出游戏模块。[ModuleDescriptor.cpp 第 756 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Projects/Private/ModuleDescriptor.cpp#L756) 按模块名称请求加载。
- [查创建函数](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Private/Modules/ModuleManager.cpp#L993) → [执行函数创建模块对象](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Private/Modules/ModuleManager.cpp#L1013) → [调用 StartupModule](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Private/Modules/ModuleManager.cpp#L1023)。
- [完整工程已有的 LyraCharacter.gen.cpp 第 149–152 行](E:/ue5/game_design/code/Nexus/Intermediate/Build/Win64/UnrealEditor/Inc/LyraGame/UHT/LyraCharacter.gen.cpp#L149) 可以看到 `ALyraCharacter` 的类信息和 `/Script/LyraGame`。这是自动生成的文件，不需要手写。
- [蓝图父类选择窗口第 6810 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Editor/UnrealEd/Private/Factories/EditorFactories.cpp#L6810) 只要求显示能做蓝图父类的候选项。[ClassViewerFilter.cpp 第 461 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Editor/ClassViewer/Private/ClassViewerFilter.cpp#L461) 检查继承资格，[第 576–577 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Editor/ClassViewer/Private/ClassViewerFilter.cpp#L576) 匹配类名、带 C++ 前缀的名字和显示名。这就是输入搜索词时最值得看的两行。

</details>

[回到第 04 课](../从零开始/04_UE怎么找到游戏主模块_LyraGameModule.cpp.md) · [上一个问题 · 不写注册宏会怎样？](04补充2_主模块注册必须写吗_删掉会怎样.md) · [学习目录](../../../00_学习目录.md)
