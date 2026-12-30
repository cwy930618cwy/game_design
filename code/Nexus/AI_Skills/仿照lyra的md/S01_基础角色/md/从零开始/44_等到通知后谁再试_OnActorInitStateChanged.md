# 第 44 课 · 刚才没通过，Hero 准备好后谁再试？

[上一课 · 43](./43_谁把四个阶段连起来_CheckDefaultInitialization.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 45](./45_角色离场时谁注销_EndPlay.md)

**打开手写文件**　[LyraPawnExtensionComponent.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h) · [LyraPawnExtensionComponent.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)

角色 A 的 `PawnExtension` 在等 Hero，刚才的函数已经返回了。又过了一会儿，Hero 拿到了输入组件。**这一次靠收到消息重新调用检查。**

## 1. 在 .h 的 public 里加一个回调

放在 `CanChangeInitState` 后、`CheckDefaultInitialization` 前。入参 `Params` 是 UE 传来的只读通知，没有出参和返回值。

```cpp
// 其他组件进入新状态时，Params 提供功能名和新状态。
virtual void OnActorInitStateChanged(const FActorInitStateChangedParams& Params) override;
```

## 2. 在 .cpp 读通知

在 `#include "Components/GameFrameworkComponentManager.h"` 下补一行。

```cpp
// 引入状态通知的完整结构，下面读取功能名和新阶段。
#include "Components/GameFrameworkComponentDelegates.h"
```

在 `CheckDefaultInitialization` 的实现上方写一个独立函数。

```cpp
// 任一其他组件取得数据时，都可能满足继续初始化的条件。
void ULyraPawnExtensionComponent::OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
    if (Params.FeatureName != NAME_ActorFeatureName && Params.FeatureState == LyraGameplayTags::InitState_DataAvailable)
    {
        CheckDefaultInitialization();
    }
}
```

## 3. 谁把 Params 送来

你在 `BeginPlay` 里已经写过 `BindOnActorInitStateChanged(NAME_None, FGameplayTag(), false)`。第一个参数允许监听这名角色的各个功能，第二个不限制阶段，最后一个表示注册时不立即补发。看[UE 第 220～226 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L220)，引擎把通知交给 `this->OnActorInitStateChanged(Params)`。

| 通知中的 FeatureName | FeatureState | 本次要不要再查 |
| --- | --- | --- |
| PawnExtension | DataAvailable | 不查，忽略自己 |
| Hero | Spawned | 不查，还在第一步 |
| Hero | DataAvailable | 再查一次 |

```text
Hero 获准进入 DataAvailable
  → 管理器写入 Hero 的新进度
  → 已登记的回调收到 Params
  → PawnExtension.OnActorInitStateChanged
  → PawnExtension.CheckDefaultInitialization
  → 第 41 课重新问一次，大家都拿到数据了吗
```

这个函数没有给 Hero 赋值，也没有在每一帧查表。如果有第三个登记功能仍然没准备好，扩展组件还能继续等它。

**对照源码**　[Nexus · LyraPawnExtensionComponent.cpp 第 46 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L46) · [Lyra 原版第 280 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L280) · [按文件查说明](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp.md)

---

[下一课 · 45　角色离场时，谁撤销登记？](./45_角色离场时谁注销_EndPlay.md)
