# 06 · 谁来发起第一次检查？

[学习目录](./学习目录.md) · [上一步 05](./05_第一次写CanChangeInitState_能进入Spawned吗.md)

[图解 · 从电源 BeginPlay 到管理器写入 Spawned](./06_图解_从电源BeginPlay到写入Spawned.md)

[答疑 · OnRegister 和 BeginPlay，为什么要分两次？](./06_答疑_OnRegister和BeginPlay为什么要分两次.md)

[源码拆解 · 拆开看 RegisterInitStateFeature 和 TryToChangeInitState](./06_源码拆解_RegisterInitStateFeature和TryToChangeInitState.md)

第 05 步写好了规则。现在让电源在开始游戏时向 UE 发出请求。

## 1. 在电源类里声明 BeginPlay

打开 `InitStateLamp.h`。找到 `ULampPowerComponent` 的 `protected:`，在 `OnRegister()` 下面写入这两行。

```cpp
    // UE 开始游戏时调用。无参数，无返回值。
    virtual void BeginPlay() override;
```

## 2. 让电源在开局请求 Spawned

打开 `InitStateLamp.cpp`。在 `GetFeatureName()` 方法结束后，`CanChangeInitState` 上方的注释之前加下面这段。

```cpp
// UE 启动电源组件时调用。无参数，无返回值。
void ULampPowerComponent::BeginPlay()
{
    Super::BeginPlay();

    // 第一次只问「电源组件已经挂到灯上了吗」。
    TryToChangeInitState(LyraGameplayTags::InitState_Spawned);
}
```

`Super::BeginPlay()` 完成父类的开局处理。`TryToChangeInitState` 来自接口。它接收一个目标阶段标签，无出参，返回 `bool` 表示这次切换是否成功。这里没有把返回值另存到变量里。

## 3. 只写了 Try，怎么执行到上一步的 Can？

跟着 [UE 第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L84) 的判断走。下面这段只用来读，**不要写进你的文件**。

```cpp
// UE 在 TryToChangeInitState 内部调用电源重写的判断。这里省略了日志。
if (!CanChangeInitState(Manager, CurrentState, DesiredState))
{
    // 拒绝时，退出本次请求。
    return false;
}
```

| 第 05 步给的答案 | 代入后 | UE 接下来做什么 |
|---|---|---|
| `true` | `if (!true)`，条件不成立 | 跳过退出语句，继续处理切换。 |
| `false` | `if (!false)`，条件成立 | 返回 `false`，原记录不变。 |

这次能找到所属的灯，得到 `true`。UE 接着调用 [HandleChangeInitState](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L95)。电源沿用[接口的空实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L50)，然后 UE 调用管理器的 `ChangeFeatureInitState`。

[组件管理器第 809 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) 才执行 `FoundState->CurrentState = FeatureState;`。

```text
灯 A 的 LampPower
    当前阶段    空 → Spawned
    bHasPower   false
    灯光        关闭
```

**已经生成和已经通电是两个问题。** 这一步只回答了第一个。对照 [06 的电源 BeginPlay](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L40)，其中第 48 行留到第 08 步。

---

[下一步 07 · 已经生成，电源有电了吗？](./07_补上第二个判断_现在有电吗.md)
