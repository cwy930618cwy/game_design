# 第 04 课 · UE 怎么找到游戏主模块？

[上一课 · LyraGame.Build.cs](03_编译游戏模块还需要哪些代码_LyraGame.Build.cs.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/LyraGameModule.cpp.md)

[先看图 · 为什么第 03 课写完 Build.cs，第 04 课就写这个 .cpp？](../答疑/04_为什么写完LyraGame.Build.cs就写LyraGameModule.cpp.md)

[继续答疑 · 空类给谁用？把注册宏展开看，它和蓝图有什么关系？](../答疑/04补充_空类给谁用_主模块宏怎么展开_和蓝图有什么关系.md)

[继续答疑 · 空类、注册宏和整个文件，哪些能省？](../答疑/04补充2_主模块注册必须写吗_删掉会怎样.md)

[用 LyraCharacter 举例 · 已经写了 ExtraModuleNames，UE 搜蓝图父类时还要看什么？](../答疑/04补充3_写了ExtraModuleNames为什么还要注册_UE怎么搜到LyraCharacter.md)

[对照第 06 课 · 主游戏模块的注册宏多做了什么？](../答疑/06_主游戏模块和普通模块的注册宏有什么区别.md)

上节课你写了 [`public class LyraGame : ModuleRules`](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L5)。这段 C# 给构建工具看，告诉它怎么编译 `LyraGame`。

**编译好以后，UE 加载 `LyraGame` 时，要创建哪个 C++ 类的对象？** 今天的答案只有一个名字，`FLyraGameModule`。

## 1. 在上节课的文件旁边新建一个 .cpp

打开手写项目的 [Source/LyraGame 文件夹](../../../../学习仿照lyra项目/Source/LyraGame/)，右键新建文件，输入 `LyraGameModule.cpp`。两个文件放在一起。

```text
学习仿照lyra项目/
└── Source/
    ├── LyraGame.Target.cs
    ├── LyraEditor.Target.cs
    └── LyraGame/
        ├── LyraGame.Build.cs     第 03 课，已经写好
        └── LyraGameModule.cpp    第 04 课，今天只写它
```

## 2. 把这几行写进去

```cpp
// UE 在这个头文件里提供了游戏模块的默认实现和下面要用的注册宏。
#include "Modules/ModuleManager.h"

// 定义 LyraGame 的 C++ 模块类。先沿用 UE 的默认行为。
class FLyraGameModule : public FDefaultGameModuleImpl
{
};

// 把 LyraGame 登记为主游戏模块，加载时使用上面的 FLyraGameModule 类。
IMPLEMENT_PRIMARY_GAME_MODULE(FLyraGameModule, LyraGame, "LyraGame");
```

先看最后一行。把它读成一句话就行。

> UE 要加载 **LyraGame** 这个模块时，就用 **FLyraGameModule** 这个类。

## 3. 最后一行的三个值从哪来？

```text
你刚写的 C++ 类名                              第 03 课写过的模块名
class FLyraGameModule                         class LyraGame : ModuleRules
          │                                          │
          ▼                                          ▼
          FLyraGameModule                            LyraGame
          │                                          │
          └── 第 1 个参数                             └── 第 2 个参数
```

| 写进去的值 | 它代表什么 | 手写时看哪里 |
| --- | --- | --- |
| `FLyraGameModule` | 模块实现类，UE 需要创建它的对象 | 对照上方 `class` 后面的名字，保留开头的 `F` |
| `LyraGame` | 模块名 | 对照 [LyraGame.Target.cs 第 10 行](../../../../学习仿照lyra项目/Source/LyraGame.Target.cs#L10) 和 [LyraGame.Build.cs 第 5 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L5)，这里不加引号 |
| `"LyraGame"` | 宏保留的第三个字符串参数 | 照 Lyra 原版写，带双引号。UE 5.6 已不靠这个参数决定项目名 |

`IMPLEMENT_PRIMARY_GAME_MODULE` 是 UE 提供的**宏**。可以先理解成编译前由它展开一段注册代码。照上面写在 `};` 外面，放在文件末尾。它没有给你接收的返回值，也不用在角色的 `BeginPlay()` 里调用。

## 4. 类里面什么都没写，UE 到底调用了谁？

看这段继承关系。

```text
IModuleInterface           提供默认的 StartupModule() 和 ShutdownModule()
    └── FDefaultModuleImpl
          └── FDefaultGameModuleImpl    告诉 UE 这是游戏模块
                └── FLyraGameModule     我们刚写的类
```

UE 加载模块时会调用它的 `StartupModule()`。我们没有重写这个方法，所以沿用父类继承下来的空实现。等将来真有模块启动时要做的事，才需要在这个类里补代码。

为什么这次只有一个 `.cpp`？这个类只在当前文件的注册宏里用到。上面定义它，下面就能使用，原版 Lyra 也是这样组织文件的。

<details>
<summary>想追到 UE 源码，点这里看宏怎样用到第一个参数</summary>

以 UE 5.6 编辑器常用的模块化构建为例。

1. [ModuleManager.h 第 1100 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Public/Modules/ModuleManager.h#L1100) 定义了主游戏模块宏，继续把前两个参数交给 `IMPLEMENT_GAME_MODULE`。
2. [第 954 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Public/Modules/ModuleManager.h#L954) 再交给 `IMPLEMENT_MODULE`。在 [第 925 行开始的实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Public/Modules/ModuleManager.h#L925) 里可以找到 `return new ModuleImplClass();`。代入第一个参数，就是创建 `FLyraGameModule` 对象。
3. [ModuleManager.cpp 第 1023 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Private/Modules/ModuleManager.cpp#L1023) 可以看到模块管理器调用 `StartupModule()`。[ModuleInterface.h 第 31 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Public/Modules/ModuleInterface.h#L31) 可以看到默认实现。

</details>

## 5. 手写到这里就停

这次只保存一个文件。最后认一下两个名字，**`LyraGame` 是模块名，`FLyraGameModule` 是它的 C++ 实现类**。手写目录还没凑齐整个工程，暂时不用编译。

[当前 S01 的实现](../../../../../Source/LyraGame/LyraGameModule.cpp) 与本课写法相同。[本机 Lyra 原版](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/LyraGameModule.cpp) 还显式重写了两个空方法 `StartupModule()` 和 `ShutdownModule()`。S01 省去了这两个空方法，保留相同的类名、父类和注册宏。

[下一课 · 编辑器工具怎么用到游戏代码？](05_编辑器工具怎么用到游戏代码_LyraEditor.Build.cs.md)
