# 第 38 课答疑 · BeginPlay 里的三个方法为什么分开写？能合成一个吗？

**可以合在一个方法里。Lyra 已经用 `BeginPlay()` 把开局要做的事排在一起了。** 真正值得单独留下的是第 ④ 步，因为角色刚进游戏时，数据可能还没到。等数据到了，只要再做 ④。

## 1. 先看原版里最短的例子

假设你进了一局联机游戏。客户端已经有了你的角色，但服务器发来的角色数据 `PawnData` 还没到。

```text
刚进游戏，执行 BeginPlay()                 过了一会儿，客户端收到 PawnData
                                          执行 OnRep_PawnData()
① 让父类完成开局处理
② 订阅这个角色身上的状态变化
③ 把扩展组件的进度设为 Spawned
④ 现在能继续吗？缺 PawnData，先停下。        ④ 现在能继续吗？再检查一次。
```

右边对应 [原版 LyraPawnExtensionComponent.cpp 第 100～103 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L100)。这就是整个方法，只看，不用抄。

```cpp
// 客户端收到角色数据的复制通知时由 UE 调用。无入参、无出参、无返回值。
void ULyraPawnExtensionComponent::OnRep_PawnData()
{
    // 从当前进度继续检查。无参数、无返回值。
    CheckDefaultInitialization();
}
```

为什么这里只写一行？这个组件已经开始游戏、已经订阅通知，也已经进入 `Spawned`。**刚刚改变的只有数据是否就绪。** 如果控制器等条件也满足，就能进入 `DataAvailable`。还缺条件，就留在当前阶段。

## 2. 你写的四行，各自回答什么问题？

[第 44 行 `Super::BeginPlay()`](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L44) 是 UE 父类的开局处理。它会把组件标记为已经开始游戏。剩下三行才是你问的初始化逻辑。

| 你的代码 | 在回答什么问题 | 实际做了什么 |
| --- | --- | --- |
| [② BindOnActorInitStateChanged](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L47) | **以后谁来提醒我？** | 订阅这个角色的功能状态变化。例如同一角色的 `Hero` 准备好时，扩展组件能收到通知。 |
| [③ TryToChangeInitState](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L50) | **我从哪一步开始？** | 这次传入 `InitState_Spawned`，请求进入第一阶段。外面的 `ensure` 检查这次请求是否成功。 |
| [④ CheckDefaultInitialization](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L53) | **我现在能走到哪一步？** | 从当前阶段往后试，条件满足就继续，缺条件就停下。条件变化后可以再调用。 |

### 有了 ②，为什么还要马上执行 ④？

假设开局时数据早就齐了。你传给 ② 的最后一个参数是 `false`，表示绑定当下不要求立刻补发已有状态的通知。如果一直等新通知，可能根本没有新的变化。④ 让组件**现在就检查一遍**。

反过来，假设自己已经到 `DataAvailable`，同一角色的 `Hero` 还没准备好。等 `Hero` 后来进入 `DataAvailable`，② 订阅的通知就派上用场了。

```text
角色数据从服务器到达 → OnRep_PawnData() ───────────┐
                                                   ├→ ④ 再检查一次
Hero 的状态发生变化 → OnActorInitStateChanged() ────┘
                      其他功能到达 DataAvailable 时
```

这是两种不同的通知。② 监听的是**功能状态变化**。`PawnData` 到达的通知由 UE 的属性复制机制发出。你可以对照原版 [第 100～103 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L100) 和 [第 280～290 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L280)，两条路径最后都调用 ④。

### 有了 ④，为什么还要单独执行 ③？

原版的 ④ 要先在下面这串状态里找到**当前阶段**，才会尝试右边的下一步。

```text
还没有阶段 ──③──→ Spawned ──④──→ DataAvailable ──④──→ DataInitialized ──④──→ GameplayReady
```

刚登记完时还没有阶段，④ 在这串状态里找不到起点。所以 ③ 先进入 `Spawned`。图里的几个 ④ 表示同一套检查逻辑，条件都齐时，**一次调用就能连续走过多个阶段**。

## 3. 如果真的合成一个方法呢？

只想让开局的代码更短，可以再包一层方法，顺序调用 ②③④。这样做能运行，和现在的 `BeginPlay()` 分工一样。

假如数据晚到时也把 ②③④ 整套重跑，就会发生两件多余的事。

- **② 又订阅了一次。** UE 会[把新的监听记录加进列表](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L884)，同一次变化可能触发多次回调。
- **③ 又请求进入 Spawned。** 假设刚才就停在 `Spawned`，[UE 发现当前状态与目标相同会返回 false](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L78)，外层 `ensure` 就可能报告失败。

也能给合并后的方法增加判断，区分“第一次开局”和“后续重试”。Lyra 直接让 `BeginPlay()` 管开局，让多个通知共用 `CheckDefaultInitialization()`。这正好省掉了到处复制开局代码的麻烦。

---

**手写版目前会停在 `Spawned`。** 上面讲的是完整 Lyra 的行为。你的第 38 课已经接好了调用，`CheckDefaultInitialization()` 和 `OnActorInitStateChanged()` 目前仍使用 [UE 接口的空实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L59)。后续课程再补推进条件。

<details>
<summary>想核对源码，按这些位置看</summary>

- [UE 父类 BeginPlay](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/ActorComponent.cpp#L1541) 处理开局并设置 `bHasBegunPlay`。
- [原版 BeginPlay 第 56～66 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L56) 依次执行 ①②③④。[UE 监听实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L211) 把状态变化交给 `OnActorInitStateChanged`。
- [原版第 213～222 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L213) 先让相关组件尝试推进，再检查自己的状态链。[第 237～262 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L237) 检查角色数据、控制器和其他功能的进度。
- [UE 的 ContinueInitStateChain 第 113～146 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L113) 先匹配当前阶段，再取下一阶段。第 ③ 步显式设置起点的原因就在这里。

</details>

[返回第 38 课](../从零开始/38_BeginPlay怎么让扩展组件进入Spawned.md) · [学习目录](../../../00_学习目录.md)
