# 05 答疑 · 谁调用 CanChangeInitState？怎么用它？

[回到第 05 步](./05_第一次写CanChangeInitState_能进入Spawned吗.md) · [学习目录](./学习目录.md)

**你现在找不到调用它的代码，是因为手写版刚写完第 05 步。** 你写了“能不能进”的规则。到第 06 步，电源才会发出“我要进 `Spawned`”的请求。

直接调用 `CanChangeInitState()` 的是 **UE 已经写好的 `TryToChangeInitState()`**。先看三行代码就能把它们连起来。

```text
① 第 06 步你要写的    TryToChangeInitState(想去的阶段)
                            ↓ UE 在这个方法里面问
② UE 源码第 84 行     if (!CanChangeInitState(管理器, 当前阶段, 想去的阶段))
                            ↓ 进入你写的方法                   ↑
③ 第 05 步你已写的    return GetOwner() != nullptr;  ── 把结果交回上面的 if
```

这篇只看调用过程。下面标着“UE 源码”的代码都在引擎里，你不用抄进项目。

## 1. 先看你已经写好的两句，哪句会去问？

打开 [你手写的 InitStateLamp.cpp](../Source/LyraGame/Tests/InitStateLamp.cpp)。按第 05 步写完时的行号看，后面加代码时可以按方法名找。

| 你已写的代码 | 执行时发生什么 | 会调用 `CanChangeInitState` 吗？ |
|---|---|---|
| [第 26 行，创建 Power](../Source/LyraGame/Tests/InitStateLamp.cpp#L26) | 给灯 A 创建一个电源组件。 | 不会。 |
| [第 43 行，RegisterInitStateFeature()](../Source/LyraGame/Tests/InitStateLamp.cpp#L43) | 管理器记下“灯 A 的 LampPower 由电源 A 实现”。当前阶段还是空的。 | 不会。 |

[第 47 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L47) 的 `bool ULampPowerComponent::CanChangeInitState(...) const` 是你在**定义方法**。它下面的大括号写的是别人调用时要执行的内容。程序不会因为 `OnRegister()` 写在它上面，就顺着文件往下执行。

## 2. 下一步你只要传一个值

看 [完整版电源的 BeginPlay 第 40～45 行](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L40)。游戏开始时，UE 会调用电源组件的 `BeginPlay()`。第 06 步会在里面加这一句。

```cpp
// 电源向 UE 请求进入 Spawned。你只传入想去的阶段。
TryToChangeInitState(LyraGameplayTags::InitState_Spawned);
```

你可能会问，**我写的判断明明要三个参数，为什么这里只传一个？** 因为你调的是 `TryToChangeInitState`，它收到目标后会把另外两个参数找齐。

## 3. UE 怎么凑齐三个参数，又怎么找到你的方法？

打开 [GameFrameworkInitStateInterface.cpp 第 64～98 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L64)。下面只摘出这次要看的几句，省略了前置检查和日志。

```cpp
// 第 67 行。当前在电源 A 上执行，所以所属 Actor 是灯 A。
AActor* MyActor = GetOwningActor();

// 第 68 行。根据灯 A 找到当前游戏的组件管理器。
UGameFrameworkComponentManager* Manager = UGameFrameworkComponentManager::GetForActor(MyActor);

// 第 69 行。调用你在第 03 步写的方法，拿到 LampPower。
const FName MyFeatureName = GetFeatureName();

// 第 76 行。问管理器，灯 A 的 LampPower 现在在哪个阶段？
FGameplayTag CurrentState = Manager->GetInitStateForFeature(MyActor, MyFeatureName);

// 第 84 行。这里才真正调用你在第 05 步写的方法。
if (!CanChangeInitState(Manager, CurrentState, DesiredState))
{
    // 第 88 行。如果电源不允许切换，就结束这一次请求。
    return false;
}
```

| 第 84 行传入的参数 | 这次实际传进去的值 |
|---|---|
| `Manager` | 第 68 行找到的组件管理器指针。 |
| `CurrentState` | 第 76 行查到的空标签。这个电源已经登记，还没进入任何阶段。 |
| `DesiredState` | `InitState.Spawned`，来自第 06 步你传的那一个值。 |

**为什么引擎里没有写 `ULampPowerComponent`，却能调用你的版本？** 你在 [头文件第 24 行](../Source/LyraGame/Tests/InitStateLamp.h#L24) 让电源继承了 `IGameFrameworkInitStateInterface`。[UE 接口第 47 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L47) 把这个方法声明成 `virtual`，你在 [第 34～35 行](../Source/LyraGame/Tests/InitStateLamp.h#L34) 用 `override` 重写了它。

这次运行 `TryToChangeInitState` 的对象就是电源 A。第 84 行的 `CanChangeInitState(...)` 可以读成 `this->CanChangeInitState(...)`。这里的 `this` 就是电源 A，因此执行你写的那一版。

## 4. 现在回到你的 return，下一行执行哪里？

跟进 [你写的第 51～53 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L51)。第一次问的时候，把刚才三个值代进去。

```text
当前阶段是空的吗？              是
目标是 Spawned 吗？            是
GetOwner() 能找到灯 A 吗？     能
                               ↓
return GetOwner() != nullptr;  →  返回 true
                               ↓
回到 UE 第 84 行                if (!true) 等于 if (false)
                               ↓
跳过第 88 行的 return false，继续执行第 95 行
```

[UE 第 95 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L95) 调用 `HandleChangeInitState`。电源没有重写它，所以沿用[接口的空实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L50)。接着第 98 行请管理器保存阶段，[管理器第 809 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) 真正赋值。

```cpp
// 管理器把灯 A 的 LampPower 记录从空标签改成 Spawned。
FoundState->CurrentState = FeatureState;
```

这时 **`LampPower` 已进入 `Spawned`，`bHasPower` 仍是 `false`，灯仍然关着**。第 05 步检查的是电源有没有挂到灯上，这次还没有问它有没有电。

## 5. 如果第一次就想跳到 DataAvailable 呢？

只在脑子里把请求的目标换一下。两次假设都从空阶段开始，不用动代码。

| 第一次请求的目标 | 你的判断返回什么 | UE 第 84 行怎么处理 | 最终阶段 |
|---|---|---|---|
| `Spawned` | 找到灯 A，返回 `true` | `if (!true)`，跳过拒绝分支，继续切换 | `Spawned` |
| `DataAvailable` | 目标不符合第一条规则，执行方法末尾的 `return false;` | `if (!false)`，进入拒绝分支，第 88 行退出 | 仍是空标签 |

这就是单独写判断方法的用处。**电源规定允许走哪一步，UE 根据答案决定是否继续，管理器保存进度。** 如果只单独调用 `CanChangeInitState`，哪怕得到 `true`，阶段也不会改变。

第 08 步还有另一个调用者 [ContinueInitStateChain 第 122 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122)，它会再问“从 `Spawned` 能不能进 `DataAvailable`”。现在先记住第一条调用路线就够了。

[继续第 06 步 · 把请求写进电源的 BeginPlay](./06_电源BeginPlay_谁发起第一次检查.md)
