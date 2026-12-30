# 第 11 课 · 四个初始化阶段怎么排序？

[上一课 · LyraGameInstance.h](10_点运行后谁来调用Init_LyraGameInstance.h.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/System/LyraGameInstance.cpp.md)

**第 09 课给四个阶段取了名字，第 10 课声明了 `Init()`，今天在 `Init()` 里告诉组件管理器这四个阶段谁先谁后。**

## 1. 先看懂第二次调用

先假设管理器里已经有了 `Spawned`（组件已创建）。现在要把 `DataAvailable`（数据已齐备）放在它后面。原版 Lyra 就这样写，先看这一句，后面有完整文件。

    // 把 DataAvailable 放在 Spawned 后面。
    ComponentManager->RegisterInitState(
        LyraGameplayTags::InitState_DataAvailable,
        false,
        LyraGameplayTags::InitState_Spawned
    );

把三个参数读成一句话，**把第 1 个状态，放在第 3 个状态的后面。** 中间的 `false` 就决定了“后面”。

| 参数 | 这次传什么 | 表示什么 |
| --- | --- | --- |
| 第 1 个 `FGameplayTag NewState` | `InitState_DataAvailable` | 要加入的新状态。来自你在 [第 09 课第 13 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.cpp#L13) 定义的标签。 |
| 第 2 个 `bool bAddBefore` | `false` | 问的是“要插在前面吗？”填 `false` 表示放后面，填 `true` 表示放前面。 |
| 第 3 个 `FGameplayTag ExistingState` | `InitState_Spawned` | 用哪个已有状态作参照。第一次调用已经把它放进列表。 |

`RegisterInitState` 没有出参，返回类型是 `void`。看它做了什么，直接看管理器保存的顺序表 `InitStateOrder`。

    调用前     Spawned

    传 false  Spawned → DataAvailable     本课用这一种
    传 true   DataAvailable → Spawned     假如只改中间的参数

## 2. 今天只写一个 .cpp

打开手写项目的 [Source/LyraGame/System](../../../../学习仿照lyra项目/Source/LyraGame/System/) 文件夹。右键 **System** → 新建文件 → 输入 `LyraGameInstance.cpp`，放在上节课的 `LyraGameInstance.h` 旁边。

上节课的头文件从版权注释或 `#pragma once` 开始，末尾保留 `};`。下面是今天完整的 `.cpp`，从版权注释复制到最后一个 `}` 即可。

    // 版权归 Epic Games 所有，保留所有权利。

    // 引入第 10 课的类声明，接下来实现其中的 Init()。
    #include "LyraGameInstance.h"

    // 引入组件管理器，使用它的 RegisterInitState 方法。
    #include "Components/GameFrameworkComponentManager.h"

    // 引入第 08 课声明的标签，使用其中的四个初始化状态。
    #include "LyraGameplayTags.h"

    // UE 初始化游戏实例时调用。无入参、无出参、无返回值。
    void ULyraGameInstance::Init()
    {
        // 先让父类初始化当前游戏实例的子系统。
        Super::Init();

        // this 是当前游戏实例。取出它的组件管理器，保存返回的指针。
        UGameFrameworkComponentManager* ComponentManager =
            GetSubsystem<UGameFrameworkComponentManager>(this);

        // 沿用 Lyra 的写法，拿到管理器后再登记顺序。
        if (ensure(ComponentManager))
        {
            // ① 组件已创建。空标签表示没有参照状态，false 表示追加到末尾。
            ComponentManager->RegisterInitState(
                LyraGameplayTags::InitState_Spawned, false, FGameplayTag());

            // ② 数据已齐备，放在“组件已创建”后面。
            ComponentManager->RegisterInitState(
                LyraGameplayTags::InitState_DataAvailable, false, LyraGameplayTags::InitState_Spawned);

            // ③ 数据已初始化，放在“数据已齐备”后面。
            ComponentManager->RegisterInitState(
                LyraGameplayTags::InitState_DataInitialized, false, LyraGameplayTags::InitState_DataAvailable);

            // ④ 可以参与游戏，放在“数据已初始化”后面。
            ComponentManager->RegisterInitState(
                LyraGameplayTags::InitState_GameplayReady, false, LyraGameplayTags::InitState_DataInitialized);
        }
    }

## 3. 四次调用，一次多一个状态

假设开始时顺序表为空。为了把图放在一行里，下面省去每个名字前面的 `LyraGameplayTags::InitState_`。

    第 1 次   Spawned
    第 2 次   Spawned → DataAvailable
    第 3 次   Spawned → DataAvailable → DataInitialized
    第 4 次   Spawned → DataAvailable → DataInitialized → GameplayReady

**为什么第一行填 `FGameplayTag()`？** 第一次还没有可以参照的状态。`FGameplayTag()` 创建一个空标签，管理器看到“空标签 + `false`”就把新状态追加到末尾。此时列表为空，所以 `Spawned` 自然排在第一位。

再看后面三次。每次调用的**第 3 个参数**，恰好是上一次调用的**第 1 个参数**。你顺着这条线读，就能自己写出第四次调用。

## 4. 这几行执行完，英雄就准备好了吗？

还没有。假设英雄 A 的数据齐了，英雄 B 的数据还没到。管理器里只有一套顺序，两个英雄的组件可以停在不同位置。

    共同顺序    Spawned → DataAvailable → DataInitialized → GameplayReady
    英雄 A                  ↑ 数据齐了
    英雄 B        ↑ 仍在等数据

今天的四次调用只给顺序表添加条目。后面学到 [LyraHeroComponent.cpp 第 73～84 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L73) 时，才会看到英雄组件怎样尝试推进、怎样判断能不能进入下一阶段。

**写到这里就停。** 保存 `LyraGameInstance.cpp`，不用打开 UE，也不用编译。

<details>
<summary>前几行的 Super、this 和 ComponentManager 分别是谁？</summary>

| 代码 | 谁调用、传什么、得到什么 |
| --- | --- |
| `void ULyraGameInstance::Init()` | UE 调用。`ULyraGameInstance::` 表示给第 10 课那个类的 `Init()` 写具体实现。`override` 已经写在头文件里。 |
| `Super::Init()` | 调用父类版本，无参数、无返回值。S01 的直接父类沿用了 `UGameInstance::Init()`，引擎在 [GameInstance.cpp 第 128 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameInstance.cpp#L128) 初始化子系统，所以先执行这一句。 |
| `GetSubsystem<UGameFrameworkComponentManager>(this)` | 尖括号指定要找的类型，括号中的 `this` 指当前游戏实例。返回该实例的组件管理器指针，找不到时可能为空。见 [GameInstance.h 第 450 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Engine/GameInstance.h#L450)。 |
| `ComponentManager` | 局部变量，保存上一步返回的指针。后面的 `->` 表示通过指针调用管理器的方法。 |
| `if (ensure(ComponentManager))` | 检查指针是否有效。有效时执行大括号里的四次登记，失败时跳过。支持诊断的构建还会报告问题。 |

</details>

<details>
<summary>对照本机 Lyra、S01 和 UE 5.6 源码</summary>

- [原版 LyraGameInstance.cpp 第 88～101 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraGameInstance.cpp#L88) 和 [S01 第 8～21 行](../../../../../Source/LyraGame/System/LyraGameInstance.cpp#L8) 的四次登记顺序、入参一致。本课把长行拆开，便于手写。
- [GameFrameworkComponentManager.h 第 349 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkComponentManager.h#L349) 可以查到三个参数的名字。
- [GameFrameworkComponentManager.cpp 第 659～668 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L659) 处理空参照。[第 671～678 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L671) 先找到参照状态的位置，`bAddBefore` 为 `false` 时把位置加一，再插入新状态。

</details>

[下一课 · 角色怎么判断能不能跳？](12_角色怎么判断能不能跳_LyraCharacterMovementComponent.h.md)
