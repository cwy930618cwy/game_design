# 第 60 课 · Hero 收到通知后怎么接着走？

[上一课 · 59](./59_两个组件会互相卡住吗_DataInitialized.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 61](./61_谁真正开始绑定_HandleChangeInitState.md)

**打开手写文件**　`Character/LyraHeroComponent.h` · `Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

第 56 课登记了监听，第 59 课写好了判断。现在还缺中间的一步。**收到消息之后，谁来把刚才没通过的判断再跑一次？**

## 1. 头文件一次声明两个入口

在 `public:` 的 `CanChangeInitState` 后面加。第一个方法接收 UE 传来的只读通知，第二个没有参数。两个都没有出参和返回值。

```cpp
// 其他组件进入新状态时，Params 提供功能名和新状态。
virtual void OnActorInitStateChanged(const FActorInitStateChangedParams& Params) override;
// 按游戏实例登记的顺序，前进到当前能到达的最远状态。
virtual void CheckDefaultInitialization() override;
```

## 2. 在 .cpp 筛选通知

紧跟管理器头文件补上通知定义。

```cpp
// 这里会访问 Params 里面的功能名和新阶段。
#include "Components/GameFrameworkComponentDelegates.h"
```

在 `EndPlay` 结束后、`CanChangeInitState` 前，先写收到消息时的处理。

```cpp
// 等待角色扩展确认数据已初始化。
void ULyraHeroComponent::OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
    if (Params.FeatureName == ULyraPawnExtensionComponent::NAME_ActorFeatureName && Params.FeatureState == LyraGameplayTags::InitState_DataInitialized)
    {
        CheckDefaultInitialization();
    }
}
```

`Params.FeatureName` 要是 `PawnExtension`，`Params.FeatureState` 要正好是 `DataInitialized`。收到它进入第二阶段的消息还不够。

## 3. 紧跟着写主动检查方法

```cpp
// 由引擎依次验证状态转换，等待中的组件会在下一次通知时继续。
void ULyraHeroComponent::CheckDefaultInitialization()
{
    // 状态顺序与游戏实例中的注册顺序一致。
    static const TArray<FGameplayTag> StateChain = {
        LyraGameplayTags::InitState_Spawned, LyraGameplayTags::InitState_DataAvailable,
        LyraGameplayTags::InitState_DataInitialized, LyraGameplayTags::InitState_GameplayReady
    };
    ContinueInitStateChain(StateChain);
}
```

这里传入 Hero 的四阶段数组。方法返回本轮到达的阶段，代码不需要另存一份。和[第 43 课](./43_谁把四个阶段连起来_CheckDefaultInitialization.md)相比，Hero 没有调用 `CheckDefaultInitializationForImplementers()`。统一提醒其他功能的工作留给扩展组件。

```text
谁能叫到 Hero.CheckDefaultInitialization()？
  ├─ Hero.BeginPlay                         开局自己查一次
  ├─ 扩展组件检查其他实现者 → UE 第 165 行    其他条件有变化时再问
  └─ Hero.OnActorInitStateChanged            收到扩展进入第三步的消息
                    ↓
          Hero.ContinueInitStateChain
                    ↓
          Hero.CanChangeInitState
```

[UE 第 165 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L165)里调用的是取出来的那个实现者，所以由扩展组件发起，也能进入 Hero 的方法。即使注册监听时没有补发旧消息，主动检查仍能读到管理器里已记录的进度。

**下一处关键调用在 UE 第 128 行。** 判断通过后，引擎会先让组件做事，再保存新进度。下一课就去写这个“做事”的方法。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 64 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L64) · [Lyra 原版第 186 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L186) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 61　谁在写入新状态前调用 InitializePlayerInput？](./61_谁真正开始绑定_HandleChangeInitState.md)
