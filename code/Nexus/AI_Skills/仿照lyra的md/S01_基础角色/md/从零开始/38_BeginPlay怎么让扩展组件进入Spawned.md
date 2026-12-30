# 第 38 课 · BeginPlay 怎么让扩展组件进入 Spawned？

[上一课 · 登记 PawnExtension](37_谁调用OnRegister_怎么登记PawnExtension.md) · [学习目录](../../../00_学习目录.md) · [扩展组件实现速查](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md)

[答疑 · BeginPlay 里的三个方法为什么分开写？能合成一个吗？](../答疑/38_BeginPlay里的三个方法为什么分开写_能合成一个吗.md)

假设角色 A 刚进入游戏。上节课，管理器已经知道 A 身上有一项功能叫 `PawnExtension`。今天让它记下**这项功能已经进入第一个阶段 `InitState.Spawned`**。

```text
同一个角色，同一项功能           当前阶段
OnRegister 登记后              角色 A / PawnExtension / 暂无
BeginPlay 中切换成功后         角色 A / PawnExtension / InitState.Spawned
```

`Spawned` 在这里表示角色已经生成，扩展组件可以开始初始化。角色数据、输入等功能可能还在准备。

## 1. 在头文件里声明 BeginPlay

打开 [LyraPawnExtensionComponent.h 第 60 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L60)。找到 `protected:` 里的 `virtual void OnRegister() override;`，在它正下方、`PawnData` 的注释上方插入这两行。

```cpp
    // 组件开始游戏时由 UE 调用。无入参、无出参、无返回值。
    virtual void BeginPlay() override;
```

## 2. 在 .cpp 里补一个头文件，再写方法

打开 [LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L4)。先在顶部 `#include "LyraPawnExtensionComponent.h"` 的下面加两行。

```cpp
// 引入第 8 课声明的初始化标签，下面要用到 InitState_Spawned。
#include "LyraGameplayTags.h"
```

然后到文件底部，找到 `OnRegister()` 最后的右大括号 `}`。**在大括号外面**空一行，写下面这个完整方法。

```cpp
// UE 开始运行这个组件时调用。无入参、无出参、无返回值。
void ULyraPawnExtensionComponent::BeginPlay()
{
    // ① 让父类完成开始游戏的处理。无参数，无返回值。
    Super::BeginPlay();

    // ② 监听当前角色所有功能之后的状态变化。三个入参见下表，无出参、无返回值。
    BindOnActorInitStateChanged(NAME_None, FGameplayTag(), false);

    // ③ 传入目标状态 Spawned。切换成功返回 true，失败返回 false，无出参。
    ensure(TryToChangeInitState(LyraGameplayTags::InitState_Spawned));

    // ④ 检查还能否继续初始化。无参数，无返回值。
    CheckDefaultInitialization();
}
```

**保存两个文件就完成了。** 只抄代码块里面的内容。`OnRegister()` 和 `BeginPlay()` 由 UE 分别调用，不用在前一个方法里手动调用后一个。

## 3. 先看第 ③ 行，谁把状态改成了 Spawned？

```text
UE 开始运行角色 A
  ↓
角色 A 调用已注册组件的 BeginPlay()
  ↓
扩展组件调用 TryToChangeInitState(InitState_Spawned)
  ├─ 查谁？    GetOwningActor() → 角色 A
  ├─ 哪项功能？ GetFeatureName() → PawnExtension（第 36 课）
  └─ 去哪一步？ 传入的标签       → InitState.Spawned（第 9 课）
  ↓
检查通过，管理器把 A 的 PawnExtension 当前状态改为 Spawned
```

你在 [LyraGameplayTags.cpp 第 10 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.cpp#L10) 定义了标签，在 [LyraGameInstance.cpp 第 26 行](../../../../学习仿照lyra项目/Source/LyraGame/System/LyraGameInstance.cpp#L26) 把它登记为第一个阶段。今天才让**某个角色身上的具体组件**尝试进入这个阶段。

外面的 `ensure(...)` 用来检查返回值。假设当前已经是 `Spawned`，再请求同一个阶段，UE 会返回 `false`。真正发起切换的是括号里的 `TryToChangeInitState(...)`。

## 4. 第 ② 行三个参数怎么读？

假设 A 和 B 都在场上，下面这次监听由 A 的扩展组件发起。

| 入参 | 这次传的值 | 对角色 A 的含义 |
| --- | --- | --- |
| `FeatureName` | `NAME_None` | 监听 A 身上的所有初始化功能，包括 `PawnExtension` 和 `Hero`。 |
| `RequiredState` | `FGameplayTag()` | 传空标签，不限制要到哪个阶段才通知。 |
| `bCallIfReached` | `false` | 绑定当下不按已有进度立即回调，之后的变化仍会通知。 |

例如 A 的 `Hero` 随后进入 `DataAvailable`，A 的扩展组件会收到 `OnActorInitStateChanged` 回调。B 的 `Hero` 发生同样的变化，不会触发 A 的这次监听。

## 5. 第 ④ 行为什么还走不到下一阶段？

你在第 32 课继承了 `IGameFrameworkInitStateInterface`。它已经提供 [CheckDefaultInitialization 和 OnActorInitStateChanged 的默认实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L59)，两个方法体目前都是空的，所以今天可以直接调用。

**按现在的手写代码，切换成功后会停在 `Spawned`。** 完整 Lyra 还重写了这些方法，并通过 `CanChangeInitState` 检查条件。例如 [原版第 237～243 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L237) 发现 `PawnData` 为空，就暂时不进入 `DataAvailable`。

<details>
<summary>点开对照本机 Lyra 和 UE 5.6 的调用位置</summary>

- [原版头文件第 85 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L85) 声明 `BeginPlay`。[原版实现第 56～66 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L56) 和 [S01 第 30～36 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L30) 的四个调用顺序相同。
- [UE 的 Actor.cpp 第 4748～4755 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Actor.cpp#L4748) 遍历已注册且尚未开始游戏的组件，调用它们的 `BeginPlay`。[父类第 1554 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/ActorComponent.cpp#L1554) 设置开始游戏的标记。
- [监听方法第 211～226 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L211) 取到所属角色，绑定 `OnActorInitStateChanged`。[管理器第 1080～1081 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L1080) 判断功能名和目标状态是否匹配。
- [尝试切换第 64～98 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L64) 读取当前状态，调用 `CanChangeInitState`，通过后通知管理器。[管理器第 809～812 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) 保存新状态并通知监听者。
- [原版第 213～222 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L213) 实现了后续阶段的推进逻辑。手写版要先补齐每一步的条件，避免直接沿用[接口默认返回 true 的判断](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L47)。

</details>

下一课写 `CanChangeInitState()`，先看从“暂无状态”进入 `Spawned` 时，Lyra 要检查什么。

[下一课 · 谁决定能不能进入 Spawned？](39_谁决定能不能进入Spawned_CanChangeInitState.md)
