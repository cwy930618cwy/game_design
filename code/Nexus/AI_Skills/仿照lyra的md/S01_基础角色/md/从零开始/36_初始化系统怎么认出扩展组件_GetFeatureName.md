# 第 36 课 · 初始化系统怎么认出扩展组件？

[上一课 · 扩展组件的构造函数](35_创建扩展组件时谁调用构造函数_LyraPawnExtensionComponent.cpp.md) · [学习目录](../../../00_学习目录.md) · [头文件速查](../Source/LyraGame/Character/LyraPawnExtensionComponent.h.md)

[答疑 · 为什么把 "PawnExtension" 写死？换个角色要改名吗？](../答疑/36_为什么把PawnExtension写死_角色不同要改名吗.md)

原版 Lyra 的英雄组件准备初始化输入之前，会先确认**当前角色的扩展组件有没有完成数据初始化**。

UE 的组件管理器需要知道查哪个角色、查它的哪项功能。今天给扩展组件的这项功能取名 `PawnExtension`。

```text
假设此时有两个角色

角色 A ── PawnExtension ── DataInitialized   已完成数据初始化
角色 B ── PawnExtension ── DataAvailable     数据已到，还没初始化完
```

名字相同，管理器会先按角色找到各自的记录。查 A 得到“已完成”，查 B 得到“还没完成”。

## 1. 在 .h 里声明名字，写一个返回它的方法

打开 [LyraPawnExtensionComponent.h 第 28 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L28)。找到上次写的构造函数声明，在它的分号下面、`FindPawnExtensionComponent` 的注释上方插入这段。保持在 `public:` 里。

```cpp
    // 扩展组件共用的功能名。具体的名字在 .cpp 里定义。
    static const FName NAME_ActorFeatureName;

    // 初始化接口登记本组件时会调用它。无入参、无出参，返回本组件的功能名。
    virtual FName GetFeatureName() const override
    {
        // 把功能名 PawnExtension 交给调用者。
        return NAME_ActorFeatureName;
    }
```

- `static const FName` 让所有扩展组件共用同一个名字。每个角色的初始化进度由管理器分别保存。
- `override` 对应你在 [第 20 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L20) 继承的 `IGameFrameworkInitStateInterface`。它的 [GetFeatureName 默认返回 NAME_None](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L36)。只有返回了有效名字，管理器才能按名字登记这项功能。

## 2. 在 .cpp 里填上名字

打开 [LyraPawnExtensionComponent.cpp 第 4 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L4)。在 `#include "LyraPawnExtensionComponent.h"` 下面、构造函数的注释上方，加下面这两行。注意放在构造函数的大括号**外面**。

```cpp
// 定义扩展组件的静态成员，功能名与原版 Lyra 一致。
const FName ULyraPawnExtensionComponent::NAME_ActorFeatureName("PawnExtension");
```

**两个文件保存好，手写部分就完成了。** `.h` 里的 `static` 已经说明它属于整个类，`.cpp` 定义时用 `ULyraPawnExtensionComponent::` 指明所属的类，不再写一次 `static`。

## 3. 为什么上次已经取过名字，今天还要写一个？

| 在哪里写 | 名字 | 用在哪里 |
| --- | --- | --- |
| [第 33 课的 CreateDefaultSubobject](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L82) | `PawnExtensionComponent` | UE 创建的组件对象叫什么 |
| 今天的 `NAME_ActorFeatureName` | `PawnExtension` | 管理器用哪个名字记录这项功能的初始化进度 |

第 34 课的 `FindPawnExtensionComponent` 按**类型**找组件。今天的 `GetFeatureName()` 返回一个 **`FName` 名字**。这两个方法返回的东西不同。

## 4. 原版到底在哪儿用？看一次登记、一次查询

**登记时，UE 调用你今天写的方法。** 原版 [OnRegister 第 53 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L53) 调用了 `RegisterInitStateFeature()`。继续看 [UE 接口第 172～182 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L172)，可以看到下面这条调用顺序。

```text
扩展组件 OnRegister()
    ↓
RegisterInitStateFeature()
    ├── GetOwningActor()  → 角色 A
    ├── GetFeatureName()  → PawnExtension    ← 今天写的
    └── RegisterFeatureImplementer(角色 A, PawnExtension, A 的扩展组件)
```

**查询时，英雄组件直接拿同一个名字去问管理器。** 这是 [原版 LyraHeroComponent.cpp 第 134 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L134) 里的查询部分，拆成三行参数方便看。只读，不用抄。

```cpp
// 查询指定角色的功能是否已达到目标阶段或更晚阶段。无出参，返回 true 或 false。
Manager->HasFeatureReachedInitState(
    // 查哪个角色？当前英雄组件所属的 Pawn。
    Pawn,
    // 查哪项功能？今天定义的 PawnExtension。
    ULyraPawnExtensionComponent::NAME_ActorFeatureName,
    // 至少要到哪一步？第 11 课登记的第三阶段。
    LyraGameplayTags::InitState_DataInitialized);
```

按开头的例子，传入角色 A 返回 `true`，传入角色 B 返回 `false`。原版这一行还要求玩家状态 `LyraPS` 有效，两个条件都满足，英雄组件才可以进入这一阶段。

<details>
<summary>对照源码，为什么两个角色的记录不会混在一起？</summary>

- [原版头文件第 36～39 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L36) 声明名字并返回它，[实现文件第 20 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L20) 定义字符串。原版按成员导出 `UE_API`。你的类已在类名上使用 `LYRAGAME_API`，本课沿用 [S01 头文件第 21～23 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h#L21) 的写法。
- [UE 管理器第 817～844 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L817) 先检查角色与名字，再通过 `FindOrAddActorData(Actor)` 找到这个角色的记录，然后在其中比较 `FeatureName`。
- [UE 第 720～723 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L720) 比较当前阶段和目标阶段。阶段顺序见你手写的 [LyraGameInstance.cpp 第 25～39 行](../../../../学习仿照lyra项目/Source/LyraGame/System/LyraGameInstance.cpp#L25)。

</details>

今天写完，扩展组件已经能回答“我的功能名是什么”。下一课接着写 `OnRegister()`，让手写项目也能把这个名字登记到管理器里。

[下一课 · 谁调用 OnRegister？怎么登记 PawnExtension？](37_谁调用OnRegister_怎么登记PawnExtension.md)
