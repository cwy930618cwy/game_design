# 第 35 课 · 创建扩展组件时，谁调用构造函数？

[上一课 · 查找扩展组件](34_英雄组件怎么找到角色身上的扩展组件_FindPawnExtensionComponent.md) · [学习目录](../../../00_学习目录.md) · [扩展组件实现速查](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md)

**UE 创建组件时会调用它的构造函数。** 入口就是你在 [LyraCharacter.cpp 第 82 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L82) 写过的这句，回头看一眼即可。

```cpp
// 角色向 UE 请求创建扩展组件，等 UE 创建好后，把指针存进 PawnExtComponent。
PawnExtComponent = CreateDefaultSubobject<ULyraPawnExtensionComponent>(TEXT("PawnExtensionComponent"));
```

按执行顺序读，先看等号右边。

```text
角色构造函数执行到 CreateDefaultSubobject
    ↓
UE 创建 ULyraPawnExtensionComponent，传入 ObjectInitializer
    ↓
执行扩展组件的构造函数，设置组件自己的初始值   ← 今天写这里
    ↓
创建完成，返回组件指针，赋给角色的 PawnExtComponent
```

第 34 课的 `FindPawnExtensionComponent` 查找已经存在的组件，再查一次也不会重新执行构造函数。

## 1. 先在 .h 里加一条声明

打开 [LyraPawnExtensionComponent.h 第 25 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L25)，在 `public:` 正下方、`FindPawnExtensionComponent` 的注释上方插入下面这段。

```cpp
    // UE 创建扩展组件时调用。入参 ObjectInitializer 由引擎提供，用于初始化当前对象。
    // 构造函数无出参、无返回值。
    ULyraPawnExtensionComponent(const FObjectInitializer& ObjectInitializer);
```

`TEXT("PawnExtensionComponent")` 是你传给 `CreateDefaultSubobject` 的**对象名**。这里的 `ObjectInitializer` 由 UE 在创建对象的过程中提供，不用自己填。

## 2. 在同一个目录新建 LyraPawnExtensionComponent.cpp

在 Rider 里右键 [Source/LyraGame/Character](../../../../学习仿照lyra项目/Source/LyraGame/Character/) → 新建文件 → 输入 `LyraPawnExtensionComponent.cpp`。下面是今天这个新文件的全部内容。

```cpp
// 版权归 Epic Games 所有，保留所有权利。

// 引入刚才声明构造函数的组件类。
#include "LyraPawnExtensionComponent.h"

// UE 创建组件时传入初始化器。构造函数无出参、无返回值。
ULyraPawnExtensionComponent::ULyraPawnExtensionComponent(const FObjectInitializer& ObjectInitializer)
    // 先把初始化器交给父类 UPawnComponent。
    : Super(ObjectInitializer)
{
    // 初始时不启用这个组件的逐帧更新。
    PrimaryComponentTick.bStartWithTickEnabled = false;

    // 这个组件无需每帧工作，不注册它的主 Tick。
    PrimaryComponentTick.bCanEverTick = false;

    // 传入 true，默认允许组件参与网络复制。无出参、无返回值。
    SetIsReplicatedByDefault(true);

    // 先把角色数据引用设为空，具体配置由蓝图默认值或生成角色的代码提供。
    PawnData = nullptr;
}
```

**保存这两个文件就完成了。** `LyraCharacter.cpp` 第 82 行保持原样。上一课的查找方法已经在头文件中实现，别再复制进这个新文件。

## 3. 已经选了 SimplePawnData，为什么还写 nullptr？

你在 [B_Hero_Default](../Content/Characters/Heroes/B_Hero_Default.uasset.md) 里看到的 `SimplePawnData` 是这个蓝图选的配置。组件类本身可以给不同角色使用，所以它先从空值开始。用 Nexus 的 S01 英雄举例。

```text
C++ 构造组件时                   PawnData = nullptr
           ↓
UE 应用蓝图中保存的组件默认值     PawnData → SimplePawnData
           ↓
英雄组件之后调用 GetPawnData     读到 SimplePawnData
```

如果另一个角色没有选配置，生成代码也没有赋值，`GetPawnData` 就会返回 `nullptr`。**创建了组件和填好了角色数据是两件事。**

原版 Lyra 还有一条赋值路径。[LyraGameMode.cpp 第 356～360 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L356) 先用你上节课写的 `FindPawnExtensionComponent` 找到新角色的组件，再调用 `SetPawnData`。[组件第 93 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L93) 把传入的配置保存到 `PawnData`。

## 4. 关掉 Tick 后，组件怎么知道数据来了？

- `bStartWithTickEnabled` 决定开始时是否开启更新。`bCanEverTick` 决定这个主 Tick 能否注册。后者设为 `false`，这个组件就不用每帧检查数据了。角色的移动组件仍然照常更新。
- 原版 [SetPawnData 第 93～97 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L93) 在保存数据后直接调用 `CheckDefaultInitialization()`。数据变化时，负责赋值的代码主动通知组件继续初始化。
- `SetIsReplicatedByDefault(true)` 设置的是组件的复制开关。要让 `PawnData` 这个字段也能同步，原版还在 [头文件第 98～99 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L98) 标记了属性，并在 [实现文件第 34～39 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L34) 登记它。这部分后面再写。

<details>
<summary>对照原版 Lyra 和 UE 5.6 的具体位置</summary>

- [LyraCharacter.cpp 第 64 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L64) 发起创建。[扩展组件头文件第 33 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L33) 声明构造函数，[第 22～32 行实现](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L22) 设置默认值。原版还初始化了技能系统组件，手写项目暂未引入这个成员。
- 本课沿用手写项目已有的类级 `LYRAGAME_API`，构造函数声明和 [S01 第 18 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h#L18) 一致。相比 [S01 简化的构造函数](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L15)，本课按原版多写出 `bStartWithTickEnabled` 和 `PawnData` 的初始值。
- [UE 的 PawnComponent.h 第 23 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/PawnComponent.h#L23) 是 `Super(ObjectInitializer)` 调用的父类构造函数。[UObjectGlobals.cpp 第 4448～4453 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Private/UObject/UObjectGlobals.cpp#L4448) 展示了引擎在构造之后如何利用模板初始化子对象属性。
- [EngineBaseTypes.h 第 202～208 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Engine/EngineBaseTypes.h#L202) 定义两个 Tick 开关。[ActorComponent.cpp 第 3240～3251 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/ActorComponent.cpp#L3240) 展示了组件复制默认值的设置过程。

</details>

下一步看原版的 `NAME_ActorFeatureName` 和 `GetFeatureName()`，弄清楚初始化系统怎么认出这个扩展组件。

[下一课 · 初始化系统怎么认出扩展组件？](36_初始化系统怎么认出扩展组件_GetFeatureName.md)
