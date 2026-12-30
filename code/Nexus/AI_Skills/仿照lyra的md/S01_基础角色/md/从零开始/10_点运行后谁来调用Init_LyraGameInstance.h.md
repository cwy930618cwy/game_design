# 第 10 课 · 点「运行」后，谁来调用 Init()？

[上一课 · LyraGameplayTags.cpp](09_InputTag_Move怎么对应到InputTag.Move_LyraGameplayTags.cpp.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/System/LyraGameInstance.h.md)

**UE 创建游戏实例后，会调用这个实例的 `Init()`。** 今天我们写一个类 `ULyraGameInstance`，告诉 UE 这个项目要用自己的初始化方法。

## 1. 为什么写完标签，接着写游戏实例？

看你上节课写的 [LyraGameplayTags.cpp 第 10～19 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.cpp#L10)。前四个标签表示角色组件准备到了哪一步。

```text
Spawned          → DataAvailable  → DataInitialized → GameplayReady
组件已经创建        所需数据齐了      已用数据初始化      可以参与游戏
```

假设一个关卡里有两个英雄。英雄 A 的数据已经齐了，英雄 B 还在等数据。**它们可以处在不同的阶段，但都按同一套顺序准备。**

第 09 课给四个阶段起了名字。把标签按顺序写在文件里，组件管理器还不知道哪个阶段排在前面。Lyra 在游戏实例的 `Init()` 里把这个顺序告诉管理器。这样，两个英雄就可以共用这套顺序。

```text
一次单人游戏
└── 一个游戏实例 ULyraGameInstance
    └── Init() 给组件管理器登记一套顺序
          ├── 英雄 A 的组件   已到 DataAvailable
          └── 英雄 B 的组件   还在 Spawned
```

这张图表示谁共用这套顺序。每个组件仍然自己判断何时进入下一阶段。再生成一个英雄，也不用重新调用游戏实例的 `Init()`。

## 2. 只新建一个头文件

1. 在代码编辑器里打开手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)。
2. 右键 **LyraGame** → 新建文件夹 → 输入 `System`。
3. 右键 **System** → 新建文件 → 输入 `LyraGameInstance.h`。

```text
学习仿照lyra项目/Source/LyraGame/
├── LyraGame.Build.cs
├── LyraGameModule.cpp
├── LyraGameplayTags.h
├── LyraGameplayTags.cpp
└── System/
    └── LyraGameInstance.h     今天只写它
```

把下面的 C++ 写进新文件。最后一行是 `};`。

```cpp
// 版权归 Epic Games 所有，保留所有权利。

// 避免同一个头文件在一次编译中被重复包含。
#pragma once

// 引入父类 UCommonGameInstance 的声明。
#include "CommonGameInstance.h"

// UE 的头文件工具自动生成这个文件。它要放在本文件所有 #include 的最后。
#include "LyraGameInstance.generated.h"

// 一次游戏会话共用的游戏实例，负责登记角色组件的初始化顺序。
UCLASS(MinimalAPI, Config=Game)
class ULyraGameInstance : public UCommonGameInstance
{
    // 接入 UE 为这个类生成的代码。
    GENERATED_BODY()

public:
    // UE 初始化游戏实例时调用。无入参、无出参、无返回值。
    // 在对应的 .cpp 里登记上一课写的四个初始化阶段。
    LYRAGAME_API virtual void Init() override;
};
```

保存后，`System` 里面应该只有一个手写文件。`LyraGameInstance.generated.h` 由 UE 的头文件工具在构建时生成，**不用自己建**。

## 3. 先看懂最后一行

```cpp
// 声明要重写引擎已有的初始化方法。
LYRAGAME_API virtual void Init() override;
```

| 写法 | 怎么读 |
| --- | --- |
| `Init()` | 方法名是 `Init`。括号为空，调用时不需要传参数。 |
| `void` | 方法做完事情就结束，没有返回值。 |
| `virtual` | 这是虚函数。UE 可以通过基类指针，调用实际创建出来的那个类的实现。 |
| `override` | 表明要重写父类已有的虚函数。名字或参数写错时，编译器会提醒你。 |
| `LYRAGAME_API` | 让其他模块也能访问这个方法。第 08 课声明标签时用过它。 |
| 末尾的 `;` | 这里先声明方法，具体执行的代码下一课写进 `LyraGameInstance.cpp`。 |

如果你打开 [UCommonGameInstance 的头文件](../../../../学习仿照lyra项目/Plugins/CommonGame/Source/Public/CommonGameInstance.h#L10)，会发现里面没有写 `Init()`。继续沿着继承关系往上找一层就能看到它。

```text
UGameInstance          UE 在这里声明 virtual void Init()
    └── UCommonGameInstance    继承了这个方法
          └── ULyraGameInstance    今天写 override，接下来提供自己的实现
```

[点这里看 UE 5.6 的 GameInstance.h 第 217 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Engine/GameInstance.h#L217)。

## 4. 我没调用 Init()，UE 怎么知道该找我？

以**完整 S01 工程**的单人编辑器运行流程为例。只看这张图，手写练习暂时不用改配置。

```text
你点「运行」
    ↓
UE 读取 DefaultEngine.ini 中的 GameInstanceClass
    ↓
/Script/LyraGame.LyraGameInstance
        └─ 模块名  └─ 类名在 UE 里的写法，省去 C++ 开头的 U
    ↓
UE 创建一个 ULyraGameInstance 对象
    ↓
UE 调用这个对象的 InitializeForPlayInEditor(...)
    ↓
方法内部有一句 Init()
    ↓
实际对象是 ULyraGameInstance，所以进入 ULyraGameInstance::Init()
    ↓
下一课在这里登记四个阶段的顺序
```

这也解释了今天为什么没有写 `#include "LyraGameplayTags.h"`。头文件只声明 `Init()`，这一行里没有用到任何标签。下一课的方法体要用到它们，才在 `.cpp` 中引入。

**今天到这里就停。** 手写项目里还缺 `Init()` 的方法体。保存头文件即可，不用编译或打开 UE。

<details>
<summary>想查图里每一步的源码，点这里</summary>

1. [S01 的 DefaultEngine.ini 第 5 行](../../../../../Config/DefaultEngine.ini#L5) 用 `GameInstanceClass` 指定游戏实例类。`UCLASS` 里的 `Config=Game` 指定这个类读取配置属性时使用的配置类别。选择游戏实例类要看 `GameInstanceClass`。
2. [PlayLevel.cpp 第 2983～3000 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Editor/UnrealEd/Private/PlayLevel.cpp#L2983) 读取这个设置，用 `NewObject` 创建对象，然后调用 `InitializeForPlayInEditor`。
3. [GameInstance.cpp 第 363 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameInstance.cpp#L363) 是引擎实际写下 `Init();` 的地方。[S01 的 LyraGameInstance.cpp 第 8～19 行](../../../../../Source/LyraGame/System/LyraGameInstance.cpp#L8) 是这次调用进入的实现。

</details>

<details>
<summary>手写版和原版 Lyra 有哪些不同？</summary>

- 本课沿用 [S01 的头文件](../../../../../Source/LyraGame/System/LyraGameInstance.h)。`UCLASS` 让 UE 识别这个类，`MinimalAPI` 限制默认对外导出的类信息和接口。需要显式导出的方法单独加 `LYRAGAME_API`。你在 [第 03 课第 21 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L21) 已经引入父类所在的 `CommonGame` 模块。
- [原版 LyraGameInstance.h 第 9～33 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraGameInstance.h#L9) 把 `UE_API` 定义为 `LYRAGAME_API`，并在 `protected` 下声明 `Init()`。S01 直接写 `LYRAGAME_API`，把方法放在 `public` 下。两者都重写了引擎的同一个虚函数。
- [原版 DefaultEngine.ini 第 67 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultEngine.ini#L67) 选择了 `B_LyraGameInstance` 蓝图类，S01 直接选择 C++ 类。两边登记四个阶段的代码可以对照 [原版 LyraGameInstance.cpp 第 97～100 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraGameInstance.cpp#L97)。

</details>

[下一课 · 四个初始化阶段怎么排序？](11_四个初始化阶段怎么排序_LyraGameInstance.cpp.md)
