# 第 39 课 · 谁决定能不能进入 Spawned？

[上一课 · BeginPlay](./38_BeginPlay怎么让扩展组件进入Spawned.md) · [三个方法为什么分开写？](../答疑/38_BeginPlay里的三个方法为什么分开写_能合成一个吗.md) · [学习目录](../../../00_学习目录.md)

[答疑 · CanChangeInitState 返回 true 或 false 后，谁接着处理？](../答疑/39_CanChangeInitState返回true和false之后谁接着处理.md)

先看你上次写的 [LyraPawnExtensionComponent.cpp 第 50 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L50)。今天顺着第 ③ 步往里看。

```cpp
// 你已经写过这一句。向 UE 请求把当前扩展组件的状态切换为 Spawned。
ensure(TryToChangeInitState(LyraGameplayTags::InitState_Spawned));
```

**假设角色 A 刚生成，`PawnData` 还是空的，能进入 `Spawned` 吗？能。** 第一次切换只要确认扩展组件属于一个 `Pawn`。等到下一步要进 `DataAvailable`，才会检查 `PawnData`。

```text
BeginPlay()                         上一课写的
    ↓ 请求进入 Spawned
TryToChangeInitState(...)           UE 已经写好
    ↓ 询问这次能不能切换
CanChangeInitState(...)             今天只写这个判断
    ├── false → 拒绝这次请求，保留当前状态
    └── true  → 回到 UE，继续处理并通知管理器更新状态
```

## 1. 在头文件里声明这个判断

打开 [LyraPawnExtensionComponent.h 第 38 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L38)。找到 `GetFeatureName()` 的右大括号，在它下面、`FindPawnExtensionComponent` 的注释上面插入这段。仍然在 `public:` 里。

```cpp
    // UE 尝试切换初始化阶段时调用。无出参，返回 true 允许切换，false 拒绝切换。
    virtual bool CanChangeInitState(
        // 入参。当前角色所在游戏实例的组件管理器。
        UGameFrameworkComponentManager* Manager,
        // 入参。这个角色的 PawnExtension 现在处于哪个阶段。
        FGameplayTag CurrentState,
        // 入参。这次请求进入哪个阶段。
        FGameplayTag DesiredState) const override;
```

[UE 接口中原来的实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L47) 默认返回 `true`。写上 `override` 后，UE 问到这个扩展组件时，就会执行你下面写的规则。

## 2. 在 .cpp 末尾写实现

打开 [LyraPawnExtensionComponent.cpp 第 54 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L54)。在 `BeginPlay()` 结束的右大括号**外面**空一行，追加下面的方法。已有的 `BeginPlay()` 保持原样。

```cpp
// 入参依次为组件管理器、当前阶段、目标阶段。无出参，返回是否允许本次切换。
bool ULyraPawnExtensionComponent::CanChangeInitState(
    UGameFrameworkComponentManager* Manager,
    FGameplayTag CurrentState,
    FGameplayTag DesiredState) const
{
    // 从当前组件的拥有者取得 Pawn。没有传入参数，取不到时返回空指针。
    APawn* Pawn = GetPawn<APawn>();

    // 只处理第一次切换。当前还没有阶段，目标是 Spawned。
    if (!CurrentState.IsValid() && DesiredState == LyraGameplayTags::InitState_Spawned)
    {
        // 组件挂在 Pawn 身上就允许进入 Spawned。
        return Pawn != nullptr;
    }

    // 后面的阶段还没写，本课先拒绝其他切换请求。
    return false;
}
```

**手写到这里就停。** 头文件的方法声明末尾有分号，`.cpp` 的方法签名保留 `const`，不用再写 `override`。下一课的新条件会加在最后一句 `return false;` 上方。

## 3. 我明明只传了一个值，为什么这里收到三个？

你传给 `TryToChangeInitState` 的是目标状态。UE 取出另外两个值，再调用你写的 `CanChangeInitState`。假设角色 A 的扩展组件刚刚登记成功，第一次请求进入 `Spawned`。

| 参数 | 这次拿到什么 | 谁提供的 |
| --- | --- | --- |
| `Manager` | 负责记录进度的组件管理器 | UE 根据角色 A [取得管理器](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L68)。这一步暂时用不到它，但重写接口要保留这个参数。 |
| `CurrentState` | 空标签，表示还没有阶段 | UE 用角色 A 和 `PawnExtension` 两个条件[查当前进度](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L76)。 |
| `DesiredState` | `InitState.Spawned` | 来自你在 [BeginPlay 第 50 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L50) 传入的标签。 |

把这次的值代入判断。

```text
!CurrentState.IsValid()       还没有阶段吗？          是
DesiredState == …Spawned      这次要进 Spawned 吗？  是
                              两个条件都满足，进入大括号
Pawn != nullptr               能取到角色 A 吗？       能 → 返回 true
```

这里最容易看反的是 `!`。空标签的 `IsValid()` 返回 `false`，前面加 `!` 后就变成 `true`。

`Pawn` 和 `PawnData` 也要分开看。`Pawn` 是场上的角色 A，由 [GetPawn](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/PawnComponent.h#L27) 从组件的拥有者取得。`PawnData` 是你在第 32 课写的配置引用。**角色已经存在，配置仍然可以稍后才到。**

## 4. 返回 true 以后，谁把进度改掉？

你写的判断只回答“允许吗”。顺着 UE 源码往下看，就能找到真正赋值的那一行。

1. [UE 第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L84) 调用 `CanChangeInitState(...)`。如果结果是 `false`，这次请求到此结束。
2. 允许切换时，[第 95～98 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L95) 先调用 `HandleChangeInitState`，再请管理器执行 `ChangeFeatureInitState`。
3. [组件管理器第 809 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) 执行 `FoundState->CurrentState = FeatureState;`。这时角色 A 的 `PawnExtension` 才记为 `Spawned`。

如果已经在 `Spawned`，又请求进入 `Spawned`，UE 会在[第 79～82 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L79) 直接返回 `false`，连今天写的方法都不会再调用。

<details>
<summary>原版 Lyra 的方法为什么更长？</summary>

- [原版头文件第 40 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L40) 声明了相同的三个参数。[原版实现第 224～236 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L224) 是今天学的第一种切换。本课采用 [S01 第 70～74 行](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L70) 的简写 `return Pawn != nullptr;`，省去原版对管理器的诊断检查。
- [原版第 237～269 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L237) 还处理后面三个阶段。等写到 `DataAvailable → DataInitialized`，才需要通过 `Manager` 查看同一个角色上其他功能的进度。
- [UE 的 FGameplayTag::IsValid](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Classes/GameplayTagContainer.h#L150) 判断标签名是否有效。你手写的 [LyraGameplayTags.cpp 第 10 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.cpp#L10) 把 `InitState_Spawned` 对应到了 `InitState.Spawned`。

</details>

[下一课 · 40　配置齐了，为什么有的角色还要等控制器？](./40_谁还要等控制器_Spawned到DataAvailable.md)　继续写这个方法的第二个判断。
