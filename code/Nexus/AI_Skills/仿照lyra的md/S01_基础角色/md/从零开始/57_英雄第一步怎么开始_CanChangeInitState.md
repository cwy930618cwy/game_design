# 第 57 课 · 两个组件都有 Spawned，究竟在检查谁？

[上一课 · 56](./56_英雄等谁通知_BeginPlay.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 58](./58_玩家状态和输入何时齐全_DataAvailable.md)

**打开手写文件**　`Character/LyraHeroComponent.h` · `Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

同一名角色有两份 `CanChangeInitState`。这次进入函数时，`this` 指向 **Hero**。从这里开始连续三课只拼这一份判断函数。

## 1. 在头文件 public 的 GetFeatureName 后声明

```cpp
// 管理器传来当前状态和目标状态，返回依赖是否已经满足。
virtual bool CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const override;
```

`Manager` 是本局的组件管理器，`CurrentState` 是这名角色的 Hero 当前进度，`DesiredState` 是希望进入的阶段。没有出参。返回真允许这一步，返回假保留当前进度。`const` 表示这里负责查询。

## 2. 在 .cpp 末尾写完整的第一版

```cpp
// 每次只检查相邻的两个状态，返回真时由管理器执行这次转换。
bool ULyraHeroComponent::CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const
{
    // 从当前组件的拥有者取得 Pawn。
    APawn* Pawn = GetPawn<APawn>();
    if (!CurrentState.IsValid() && DesiredState == LyraGameplayTags::InitState_Spawned)
    {
        return Pawn != nullptr;
    }

    // 其余阶段的规则留给后两课，暂时拒绝。
    return false;
}
```

## 3. 同一个接口，为什么调到了不同的方法

```text
PawnExtension.BeginPlay → TryToChangeInitState(Spawned)
    ↓ 当前对象是扩展组件
ULyraPawnExtensionComponent::CanChangeInitState

Hero.BeginPlay          → TryToChangeInitState(Spawned)
    ↓ 当前对象是英雄组件
ULyraHeroComponent::CanChangeInitState
```

进入 [UE 接口第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L84)，虚函数按当前对象的实际类型选择实现。第一次 `CurrentState` 为空，目标为 `Spawned`，`GetPawn<APawn>()` 通过组件拥有者取角色 A。只要取得到就返回真。

**记住这份临时写法。** 下一课的新增条件放在最后的 `return false;` 上方。到第 59 课再换掉它。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 84 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L84) · [Lyra 原版第 76 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L76) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 58　Hero 为什么同时等 PlayerState、控制器和输入？](./58_玩家状态和输入何时齐全_DataAvailable.md)
