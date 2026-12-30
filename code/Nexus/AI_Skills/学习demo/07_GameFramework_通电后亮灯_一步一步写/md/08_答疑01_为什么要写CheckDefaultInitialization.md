# 08 答疑 01 · 已经写了 CanChangeInitState，为什么还要写 CheckDefaultInitialization？

[回到第 08 步](./08_把两个阶段连起来_开局为什么停住.md) · [学习目录](./学习目录.md)

把 `CheckDefaultInitialization();` 读成一句话就行。**“电源，看看你现在走到哪一步了，能继续就往下走。”**

先看你已经写好的 [InitStateLamp.cpp 第 52～55 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L52)。这两句在同一个 `BeginPlay()` 里，问的是两件事。

```cpp
// 第 52 行。先请求进入 Spawned。这次请求只管这一个目标。
TryToChangeInitState(LyraGameplayTags::InitState_Spawned);

// 第 55 行。刚才那一步走完了，看看现在还能不能继续。
CheckDefaultInitialization();
```

## 1. 先用手挡住第 55 行

假设只有第 52 行。UE 收到的目标是 `Spawned`，于是调用你写的 `CanChangeInitState`。你在[第 78 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L78)找到所属的灯，返回 `true`。管理器记下 `Spawned`，这次请求就结束了。

可你在第 07 步还写了下面这条规则。

```cpp
// 只有收到「从 Spawned 进入 DataAvailable」的请求，才会检查有没有电。
if (CurrentState == LyraGameplayTags::InitState_Spawned &&
    DesiredState == LyraGameplayTags::InitState_DataAvailable)
{
    return bHasPower;
}
```

**谁来发起这第二次请求？** 在你目前的开局代码里，就是第 55 行。挡住它以后，`BeginPlay()` 就结束了，刚才那条规则根本没机会执行。

## 2. 现在把第 55 行露出来

先不看数组，也不用记引擎函数。把手指放在你写的这几行上，按箭头走一遍。

```text
第 52 行   请求进入 Spawned
             ↓
第 78 行   有所属的灯，允许 → 管理器记下 Spawned
             ↓ 回到 BeginPlay
第 55 行   CheckDefaultInitialization()
             ↓ 进入你在第 59 行写的方法
           现在是 Spawned，下一步是 DataAvailable，试一次
             ↓ UE 再次调用 CanChangeInitState
第 85 行   return bHasPower;  现在没电，返回 false
             ↓
           这次检查结束，仍停在 Spawned
```

你可能会觉得，反正开局没电，写不写这一行，灯都没亮。**对，当前画面确实一样。** 假设有一盏灯在开局前就已经通电，区别就能看出来。下面只比较 `BeginPlay()` 刚结束时的阶段，不用改代码。

| 开局时的电源 | 挡住第 55 行 | 保留第 55 行 |
|---|---|---|
| `bHasPower = false` | 停在 `Spawned`，没问有没有电 | 停在 `Spawned`，问过了，没电 |
| `bHasPower = true` | 仍停在 `Spawned`，没问有没有电 | 检查通过，进入 `DataAvailable` |

## 3. 为什么特意把它写成一个方法？

因为**两个时机都需要做同一件事**。开局时试一次，后来供电条件变了，再从当前阶段试一次。

```text
开局时，你的 BeginPlay() ──────────┐
                                  ├─→ CheckDefaultInitialization()
后来通电时，SupplyPower() ─────────┘       从当前阶段继续尝试
```

现在你只写到了上面那条线。下面那条线在[完整版第 114～115 行](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L114)能看到。通电时先把 `bHasPower` 改成 `true`，再调用同一个方法。两处共用一份初始化顺序，以后要改顺序，只改一个地方。

**它不会自己定时检查。** “开局和通电时各检查一次”是因为这两个地方各写了一次调用。你只写声明，或只把 `bHasPower` 改成 `true`，都不会自动触发检查。

## 4. 最后回来看你问的这行声明

[InitStateLamp.h 第 38 行](../Source/LyraGame/Tests/InitStateLamp.h#L38) 写的是下面这句。

```cpp
// 声明电源自己的初始化检查方法。调用一次，就尝试从当前阶段继续。
virtual void CheckDefaultInitialization() override;
```

| 写法 | 在你的灯里怎么理解 |
|---|---|
| `virtual` 和 `override` | [UE 接口第 59 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L59) 已经定义了同名虚函数，默认函数体是空的。电源重写它，告诉 UE 自己的初始化顺序。 |
| `void` | 调用者不用接收答案。检查通过后，管理器会保存新阶段。 |
| `CheckDefaultInitialization` | 名字里的 `Default` 指这盏灯约定好的初始化顺序。再次调用会从当前进度往下试，不会重置到开头。 |
| `()` | 不用传目标。你在[方法实现](../Source/LyraGame/Tests/InitStateLamp.cpp#L59)里已经写好了阶段顺序，UE 会向管理器查询当前进度。 |
| `;` | 头文件里先声明方法。实际调用发生在 [第 55 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L55)。 |

回头再看这两个名字，记住一句就够了。**`CheckDefaultInitialization()` 发起“继续试一次”，`CanChangeInitState(...)` 回答“这一步允不允许”。**

[继续读答疑 02 · ContinueInitStateChain 里面怎么走？](./08_答疑02_拆开ContinueInitStateChain_循环怎么走.md)
