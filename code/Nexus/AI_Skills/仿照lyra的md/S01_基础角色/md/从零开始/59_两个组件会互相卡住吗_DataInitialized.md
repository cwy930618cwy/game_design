# 第 59 课 · 两边都在等对方，为什么不会一直等？

[上一课 · 58](./58_玩家状态和输入何时齐全_DataAvailable.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 60](./60_英雄怎么继续检查_CheckDefaultInitialization.md)

**打开手写文件**　`Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

**扩展组件等 Hero 到第二步，Hero 等扩展组件到第三步。** 两边等的阶段不同。只要所需数据真正到齐，就能按顺序前进。

## 1. 只替换函数末尾的兜底返回

在 `LyraHeroComponent.cpp` 自己的头文件下方补这一行。

```cpp
// 引入管理器的完整声明，用它按功能名查询进度。
#include "Components/GameFrameworkComponentManager.h"
```

在 `CanChangeInitState` 找到第 57 课最底下的临时 `return false;` 和它的注释。替换为下面这段。**保留第 58 课判断玩家配对失败时的那个 `return false;`。** 函数最后的右大括号也要留着。

```cpp
// 开始用数据前，先读同一个 Pawn 身上扩展组件的进度。
if (CurrentState == LyraGameplayTags::InitState_DataAvailable && DesiredState == LyraGameplayTags::InitState_DataInitialized)
{
    return Manager->HasFeatureReachedInitState(Pawn, ULyraPawnExtensionComponent::NAME_ActorFeatureName, LyraGameplayTags::InitState_DataInitialized);
}
```

```cpp
// 最后只放行 DataInitialized 到 GameplayReady。
return CurrentState == LyraGameplayTags::InitState_DataInitialized && DesiredState == LyraGameplayTags::InitState_GameplayReady;
```

## 2. 两种查询放到一起读

| 谁在问 | 向管理器提的问题 | 最低要求 |
| --- | --- | --- |
| [扩展组件](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L81) | `HaveAllFeaturesReachedInitState` 查同一角色上登记的所有功能 | 大家都到 DataAvailable |
| [英雄组件](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L107) | `HasFeatureReachedInitState` 只查名字为 PawnExtension 的那项 | 它到 DataInitialized |

本课三个入参依次是角色 A、扩展组件的功能名、要求达到的最低阶段。无出参，返回布尔值。[UE 的查询实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L720)会比较先后，所以扩展组件已经到了 GameplayReady 也算满足。

## 3. 用一条可能的顺序看为什么不会互相等死

```text
                 PawnExtension          Hero
配置和控制器到齐   DataAvailable          Spawned
输入也到了         DataAvailable          DataAvailable       ← 这一步不等扩展进入第三步
大家都到第二步     DataInitialized        DataAvailable
Hero 查询通过      至少 DataInitialized   DataInitialized     ← 到这里才开始用数据
各自继续           GameplayReady          GameplayReady
```

表里是依赖关系的一种展开。实际通知可能穿插执行，扩展组件也可能在 Hero 继续之前已经走到最后。要是一直没有 PlayerState，Hero 会停在第一步，扩展组件就可能一直等。这时要回头查[第 58 课](./58_玩家状态和输入何时齐全_DataAvailable.md)所需的数据。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 105 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L105) · [Lyra 原版第 129 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L129) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 60　Hero 收到通知后怎么接着走？](./60_英雄怎么继续检查_CheckDefaultInitialization.md)
