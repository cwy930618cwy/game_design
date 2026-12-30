# 08 答疑 02 · 拆开 ContinueInitStateChain(StateChain)

[回到第 08 步](./08_把两个阶段连起来_开局为什么停住.md) · [答疑 01 · 为什么需要这次检查](./08_答疑01_为什么要写CheckDefaultInitialization.md) · [UE 5.6 源码第 101～147 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L101)

先看 [你写的第 62～68 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L62)。这次调用可以读成一句话。

**“灯 A 的电源，你现在走到哪一步了？按这张顺序表试着往后走，最后告诉我停在哪一步。”**

```cpp
// 你给电源规定的顺序。数组里只有两个阶段。
static const TArray<FGameplayTag> StateChain = {
    LyraGameplayTags::InitState_Spawned,
    LyraGameplayTags::InitState_DataAvailable
};

// 把顺序表交给 UE。本例不需要另外保存它返回的阶段。
ContinueInitStateChain(StateChain);
```

两个阶段之间只有一条路。先记住这张图。

```text
数组下标            [0]                          [1]
数组内容          Spawned   ── 尝试往后走 ──→   DataAvailable
                    ↑                             ↑
              当前已经到这里                 想到这里，要有电
```

## 1. 一个数组传进去，为什么出来的是一个标签？

打开 [UE 接口声明第 56 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L56)。下面都是读引擎源码，不用抄到你的文件里。

```cpp
// 输入一份有顺序的阶段列表，返回这次检查结束时所处的阶段。
UE_API virtual FGameplayTag ContinueInitStateChain(const TArray<FGameplayTag>& InitStateChain);
```

| 位置 | 写法 | 在灯 A 里是什么意思 |
|---|---|---|
| 唯一入参 | `const TArray<FGameplayTag>& InitStateChain` | 你这里叫 `StateChain`，传进 UE 后形参叫 `InitStateChain`。`&` 表示引用同一份数组，`const` 表示只读。 |
| 返回值 | `FGameplayTag` | 例如 `InitState.Spawned`。它告诉调用者最后停在哪个阶段。 |
| 输出参数 | 无 | 每盏灯的实际进度由管理器保存。 |

**数组只规定顺序。** 就算灯 A 和灯 B 共用这份数组，灯 A 可以在 `Spawned`，灯 B 可以已经到了 `DataAvailable`。所以 UE 要先查当前这盏灯的记录。

## 2. 第 103～114 行 · 找到电源 A 的当前阶段

[打开 UE 的这段源码](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L103)。前四行和之前的 `TryToChangeInitState` 一样。

```cpp
// 第 103 行。当前执行方法的对象，就是电源 A。
UObject* ThisObject = Cast<UObject>(this);

// 第 104 行。电源 A 的拥有者是灯 A。
AActor* MyActor = GetOwningActor();

// 第 105 行。通过灯 A 找到这局游戏的组件管理器。
UGameFrameworkComponentManager* Manager = UGameFrameworkComponentManager::GetForActor(MyActor);

// 第 106 行。调用你写的 GetFeatureName，取得 LampPower。
const FName MyFeatureName = GetFeatureName();

// 第 108～111 行。缺少必要对象时，直接返回一个空标签。
if (!Manager || !ThisObject || !MyActor)
{
    return FGameplayTag();
}

// 第 113 行。先从数组的第 0 项开始看。
int32 ChainIndex = 0;

// 第 114 行。向管理器查询灯 A 身上的 LampPower 实际到了哪一步。
FGameplayTag CurrentState = Manager->GetInitStateForFeature(MyActor, MyFeatureName);
```

这里最容易混的是两个变量。

- `ChainIndex = 0` 表示**正在看数组的第几项**。每次调用都重新从 0 开始看。
- `CurrentState = Spawned` 表示**电源实际在哪个阶段**。这个值来自[管理器的记录](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L708)。假设你在 [第 52 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L52) 已经成功进入了 `Spawned`。

所以每次把 `ChainIndex` 设为 `0`，不会把电源的进度重置为第一项。

## 3. 第 117～122 行 · 拆开 while 和两个 if

先跟着灯 A 开局没电的情况走。这几行可以分成三个问题。

### 第一个问题 · 数组里还有下一项吗？

```cpp
// 第 117 行。只有后面还有一项，才进入循环。
while (ChainIndex < InitStateChain.Num() - 1)
```

`Num()` 返回元素数量。两项的下标分别是 `0` 和 `1`。把值代进去。

```text
ChainIndex = 0
Num()      = 2

0 < 2 - 1
0 < 1        → true，进入循环
```

为什么减 1？因为等会儿要读取 `[ChainIndex + 1]`。当下标已经是 `1` 时，再往后取就是 `[2]`，数组里没有这一项。

### 第二个问题 · 现在看的这一项，是电源实际所在的阶段吗？

```cpp
// 第 119 行。左边来自管理器，右边来自数组。
if (CurrentState == InitStateChain[ChainIndex])
```

这次代入就是 `Spawned == StateChain[0]`，也就是 `Spawned == Spawned`。条件成立，往下读。

如果两边不相等，UE 会跳过这次尝试，走到第 143 行，换一个下标再找。

### 第三个问题 · 下一项是什么，电源允许过去吗？

```cpp
// 第 121 行。下标 0 加 1 等于 1，取出 DataAvailable。
FGameplayTag DesiredState = InitStateChain[ChainIndex + 1];

// 第 122 行。把当前阶段和目标阶段传给你写的判断。
if (CanChangeInitState(Manager, CurrentState, DesiredState))
```

这就是你第 07 步写的 `return bHasPower;` 真正被用到的地方。

```text
UE 第 122 行
    │ 当前是 Spawned，目标是 DataAvailable
    ▼
你的 InitStateLamp.cpp 第 82～85 行
    │ return bHasPower;    开局没电，返回 false
    ▼
UE 第 122 行收到 false
    └─ 跳过第 128、131、134 行，进入 else
```

[点开你手写的第 85 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L85) · [点开 UE 接收结果的第 122 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122)

## 4. 开局没电 · 为什么会停，为什么没有一直问？

[UE 第 136～140 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L136) 的 `else` 只写一条详细日志，记录这次切换没通过。**这里没有 `return false;`，也没有 `break;`。** 程序接着执行循环末尾的这一句。

```cpp
// 第 143 行。把正在查看的数组下标加 1。
ChainIndex++;
```

```text
加之前   ChainIndex = 0     CurrentState = Spawned
加之后   ChainIndex = 1     CurrentState = Spawned
              ↓
回到第 117 行，重新算 1 < 2 - 1
                       1 < 1 → false，退出 while
              ↓
第 146 行 return CurrentState; → 返回 Spawned
```

**下标加了 1，电源的阶段没有变。** 这次函数调用已经结束了。`while` 遍历的是数组，等电这件事要靠以后有人再调用一次。

## 5. 假设通了电 · 刚才跳过的三行会做什么？

假设 `bHasPower` 现在为 `true`，电源又调用了一次这个方法。[完整版第 114～115 行](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L114) 就是这个场景。管理器记着上次停在 `Spawned`，所以这次仍尝试同一个目标。区别是第 122 行通过了。

[UE 第 124～125 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L124) 先记录即将切换的日志，然后才执行下面三句。

```cpp
// 第 128 行。先让电源处理本次切换。电源没有重写它，默认实现为空。
HandleChangeInitState(Manager, CurrentState, DesiredState);

// 第 131 行。让管理器保存阶段并处理通知。ensure 检查这次写入的结果。
ensure(Manager->ChangeFeatureInitState(MyActor, MyFeatureName, ThisObject, DesiredState));

// 第 134 行。从管理器重新读取实际阶段，更新本次调用中的局部变量。
CurrentState = Manager->GetInitStateForFeature(MyActor, MyFeatureName);
```

第 131 行和第 134 行分别改了两个地方。

| 执行位置 | 管理器里保存的阶段 | 函数里的 `CurrentState` |
|---|---|---|
| 进入成功分支前 | `Spawned` | `Spawned` |
| 第 131 行写入成功后 | **`DataAvailable`** | `Spawned` |
| 第 134 行重新读取后 | `DataAvailable` | **`DataAvailable`** |

[管理器第 809 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) 真正写入了记录。第 134 行重新查一次，就能拿到管理器处理完这次变化后的实际进度。

接着第 143 行同样执行 `ChainIndex++`，下标变成 1，循环结束。现在第 146 行返回的是 `DataAvailable`。

## 6. 把刚才拆开的循环拼回来

下面保留 [UE 第 117～146 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L117) 的判断、调用和大括号。两条 `UE_LOG` 用中文注释代替。注意 `ChainIndex++` 在两个 `if` 的外面、`while` 的里面。

```cpp
// 还有下一项，才进入这一轮。
while (ChainIndex < InitStateChain.Num() - 1)
{
    // 找到当前阶段所在的位置，才去问能不能切换。
    if (CurrentState == InitStateChain[ChainIndex])
    {
        // 下一项就是这次尝试的目标。
        FGameplayTag DesiredState = InitStateChain[ChainIndex + 1];

        // 调用你写的规则。灯 A 走这一步时，答案由 bHasPower 决定。
        if (CanChangeInitState(Manager, CurrentState, DesiredState))
        {
            // 原版在这里记录即将切换的日志，然后让当前组件先处理。
            HandleChangeInitState(Manager, CurrentState, DesiredState);

            // 通知管理器更新记录并处理回调。
            ensure(Manager->ChangeFeatureInitState(MyActor, MyFeatureName, ThisObject, DesiredState));

            // 重新读回实际阶段，为下一轮准备。
            CurrentState = Manager->GetInitStateForFeature(MyActor, MyFeatureName);
        }
        else
        {
            // 原版在这里记录拒绝切换的日志。当前阶段保持不变。
        }
    }

    // 匹配、没匹配、允许、拒绝，都会走到这里。
    ChainIndex++;
}

// 离开循环后，交回最后读到的阶段标签。
return CurrentState;
```

**为什么前面还要有第 52 行的 `TryToChangeInitState(Spawned)`？** 假设删掉它，管理器当前记录就还是空标签。第 119 行比较“空标签等于 Spawned 吗”，得到 `false`，连你的 `CanChangeInitState` 都不会调用。这个循环要先找到当前位置，才会尝试下一项。

<details>
<summary>这盏灯只循环一次，原版 Lyra 为什么要写 while？</summary>

[原版 Lyra 的第 218～221 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L218) 传了四个阶段。假设这次从 `Spawned` 开始，而且每一步条件都满足。

| 下标 | 当前阶段 | 本轮想去哪里 |
|---|---|---|
| 0 | `Spawned` | `DataAvailable` |
| 1 | `DataAvailable` | `DataInitialized` |
| 2 | `DataInitialized` | `GameplayReady` |

每次成功后第 134 行会重新拿到进度，所以同一次调用可以前进好几步。如果第一轮就失败，实际阶段仍是 `Spawned`。即使下标走到 1 和 2，第 119 行也匹配不上后面的起点，不会跳过中间阶段。

</details>

## 7. 为什么你第 68 行没用变量接住返回值？

下面两种写法只选一种。你现在的写法已经够了。

```cpp
// 写法 A。管理器会保存进度，后面的代码不需要再使用返回值。
ContinueInitStateChain(StateChain);
```

```cpp
// 写法 B。假如后面需要使用最终阶段，可以把返回值存进局部变量。
const FGameplayTag ReachedState = ContinueInitStateChain(StateChain);
```

`ReachedState` 接收的是阶段标签。没有保存这个局部结果，管理器里写好的记录依然存在。

最后把三个方法的返回值分开看。

| 方法 | 开局没电 | 后来通电，再试成功 |
|---|---|---|
| `CanChangeInitState(...)` 回答能不能走 | `false` | `true` |
| `ContinueInitStateChain(...)` 回答最后停在哪 | `Spawned` | `DataAvailable` |
| `CheckDefaultInitialization()` 发起整次检查 | `void`，无返回值 | `void`，无返回值 |

[回到你的第 68 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L68) · [回第 08 步](./08_把两个阶段连起来_开局为什么停住.md)
