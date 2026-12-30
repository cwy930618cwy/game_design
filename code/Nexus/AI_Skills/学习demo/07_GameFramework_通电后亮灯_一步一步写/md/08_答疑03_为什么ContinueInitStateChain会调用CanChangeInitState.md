# 08 答疑 03 · 为什么 ContinueInitStateChain 会调用 CanChangeInitState？

**因为 UE 在 `ContinueInitStateChain()` 的函数体里，亲手写了下面这句调用。** 打开 [GameFrameworkInitStateInterface.cpp 第 122 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122)，先只看这一行。

```cpp
// UE 得先执行括号里的函数，拿到 true 或 false，才能决定走哪条分支。
if (CanChangeInitState(Manager, CurrentState, DesiredState))
```

## 1. 把这一行拆成两句，你就能看见调用了

下面是同一行的等价写法，只用来读，不用加进你的文件。

```cpp
// 第一句。调用电源的判断方法，把它返回的 true 或 false 存起来。
const bool bAllowed = this->CanChangeInitState(Manager, CurrentState, DesiredState);

// 第二句。等第一句执行完，if 才能读到结果。
if (bAllowed)
{
    // 允许时，UE 继续执行切换。
}
else
{
    // 拒绝时，UE 保留原阶段。
}
```

原版省略了临时变量 `bAllowed`，把函数调用直接放进了 `if (...)`。即使最后的答案是 `false`，**判断方法也已经执行过了**，否则 UE 从哪儿拿到这个 `false` 呢？

## 2. 从你的第 68 行出发，跟着调用走一圈

假设灯 A 的电源已经进入 `Spawned`，现在还没电。下面两处“你的代码”都在同一个 `InitStateLamp.cpp` 里。

```text
你的第 68 行   ContinueInitStateChain(StateChain);
    │          进入 UE 写好的方法
    ▼
UE 第 122 行   if (CanChangeInitState(...))     ← 这句还没算完
    │                   │
    │                   └── 调用你写的判断
    │                             ↓
    │            你的第 72 行   ULampPowerComponent::CanChangeInitState(...)
    │                             ↓
    │            你的第 85 行   return bHasPower;   当前没电，返回 false
    │                             │
    ◀─────────────────────────────┘
UE 第 122 行   if (false)                      ← 现在才知道走 else
    ↓
UE 第 146 行   return CurrentState;            返回 Spawned
    ↓
你的第 68 行   ContinueInitStateChain 这一次调用到这里才结束
```

按这个顺序打开源码就能跟着看一遍。

[你的第 68 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L68) → [UE 第 122 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122) → [你的第 72 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L72) → [你的第 85 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L85) → [回到 UE 第 122 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122)。

## 3. UE 没有写 Power，怎么知道该调用我写的版本？

先看你在 [第 59 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L59) 写的方法名。`ULampPowerComponent::CheckDefaultInitialization()` 属于电源组件。假设现在工作的是电源 A，那么这里的 `this` 就指向电源 A。

```cpp
// 你第 68 行的写法。
ContinueInitStateChain(StateChain);

// 上面这句也可以这样读。二选一，不要写两遍。
this->ContinueInitStateChain(StateChain);
```

进入 UE 的方法后，执行这次调用的仍然是**同一个电源 A**。所以 UE 第 122 行省略的 `this->` 仍然指向它。

- [UE 接口第 47 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L47) 把 `CanChangeInitState` 声明为 `virtual`，允许不同组件提供自己的判断。
- [你在头文件第 24 行](../Source/LyraGame/Tests/InitStateLamp.h#L24) 让电源接入这个接口，又在 [第 34～35 行](../Source/LyraGame/Tests/InitStateLamp.h#L34) 用 `override` 提供了电源自己的判断。

**第 122 行决定“什么时候调用”，`virtual` 和 `override` 决定“调用谁写的版本”。** 仅仅写上 `override`，方法不会自己运行。

## 4. 每次调用 ContinueInitStateChain，都会进入我的判断吗？

要看有没有走到第 122 行。你给的数组里只有 `[Spawned, DataAvailable]` 两项。

| 管理器里电源的当前阶段 | [UE 第 119 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L119) 比较当前阶段和数组第 0 项 | 这次会执行你的判断吗？ |
|---|---|---|
| `Spawned` | `Spawned == Spawned`，成立 | 会。第 121 行取出目标 `DataAvailable`，第 122 行调用你的方法。 |
| 空标签 | 空标签和 `Spawned` 不相等 | 不会。还没到数组的起点。 |
| `DataAvailable` | `DataAvailable` 和 `Spawned` 不相等 | 不会。已经到最后一项，没有下一步。 |

<details>
<summary>展开看完整方法。保留 UE 5.6 的全部代码语句，两条日志也在，中文注释放在对应行上方。</summary>

[原文件第 101～147 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L101)。先找第 122 行，再看它外面的 `if` 和 `while`。

```cpp
// 第 101 行。接口在电源 A 身上执行。传入只读的阶段数组，返回最后到达的阶段标签。
FGameplayTag IGameFrameworkInitStateInterface::ContinueInitStateChain(const TArray<FGameplayTag>& InitStateChain)
{
    // 第 103 行。把当前接口对应的对象取出来。在这个例子里就是电源 A。
    UObject* ThisObject = Cast<UObject>(this);
    // 第 104 行。从电源组件找到它所属的灯 A。
    AActor* MyActor = GetOwningActor();
    // 第 105 行。通过灯 A 获取所在游戏实例的组件管理器。
    UGameFrameworkComponentManager* Manager = UGameFrameworkComponentManager::GetForActor(MyActor);
    // 第 106 行。同样是一次方法调用。这里会进入电源重写的 GetFeatureName，得到 LampPower。
    const FName MyFeatureName = GetFeatureName();

    // 第 108 行。缺少管理器、实现对象或所属灯中的任意一个，就提前结束。
    if (!Manager || !ThisObject || !MyActor)
    {
        // 第 110 行。没有足够信息查进度，返回空标签。
        return FGameplayTag();
    }

    // 第 113 行。从数组下标 0 开始查找。
    int32 ChainIndex = 0;
    // 第 114 行。读取灯 A 的 LampPower 实际所在的阶段。这里假设读到了 Spawned。
    FGameplayTag CurrentState = Manager->GetInitStateForFeature(MyActor, MyFeatureName);

    // 第 117 行。只检查还有下一项的位置。两项数组第一次比较的是 0 < 1。
    while (ChainIndex < InitStateChain.Num() - 1)
    {
        // 第 119 行。只在数组当前项和电源实际阶段相等时尝试切换。这里是 Spawned == Spawned。
        if (CurrentState == InitStateChain[ChainIndex])
        {
            // 第 121 行。取出数组的下一项，作为这次想去的目标 DataAvailable。
            FGameplayTag DesiredState = InitStateChain[ChainIndex + 1];
            // 第 122 行。关键行。先调用电源的 CanChangeInitState，拿到 bool，再由 if 决定走哪一边。
            if (CanChangeInitState(Manager, CurrentState, DesiredState))
            {
                // 第 124 行。收到 true 时，记录即将进行的切换。下一行依次提供灯名、功能名、网络角色、起点和目标。
                UE_LOG(LogModularGameplay, Verbose, TEXT("ContinueInitStateChain: Transitioning %s:%s (role %d) from %s to %s"),
                    *MyActor->GetName(), *MyFeatureName.ToString(), MyActor->GetLocalRole(), *CurrentState.ToString(), *DesiredState.ToString());

                // 第 128 行。通知组件执行本地切换处理。电源沿用接口的空实现。
                HandleChangeInitState(Manager, CurrentState, DesiredState);

                // 第 131 行。让管理器记录新阶段并处理通知，ensure 检查写入结果。
                ensure(Manager->ChangeFeatureInitState(MyActor, MyFeatureName, ThisObject, DesiredState));

                // 第 134 行。重新读取管理器记录的阶段，供下一轮判断使用。
                CurrentState = Manager->GetInitStateForFeature(MyActor, MyFeatureName);
            }
            // 第 136 行。开局没电，电源返回 false，所以本例第一次走到这里。
            else
            {
                // 第 138 行。记录本次切换没有通过。下一行依次提供灯名、功能名、网络角色、起点和目标。
                UE_LOG(LogModularGameplay, Verbose, TEXT("ContinueInitStateChain: Cannot transition %s:%s (role %d) from %s to %s"),
                    *MyActor->GetName(), *MyFeatureName.ToString(), MyActor->GetLocalRole(), *CurrentState.ToString(), *DesiredState.ToString());
            }
        }

        // 第 143 行。只把数组下标加一。两项数组此时下标变成 1，下一次判断 1 < 1 不成立。
        ChainIndex++;
    }

    // 第 146 行。返回当前阶段标签。开局没电时返回 Spawned。
    return CurrentState;
}
```

</details>

[回到第 08 步](./08_把两个阶段连起来_开局为什么停住.md) · [答疑 02 · 循环和下标怎么走](./08_答疑02_拆开ContinueInitStateChain_循环怎么走.md)
