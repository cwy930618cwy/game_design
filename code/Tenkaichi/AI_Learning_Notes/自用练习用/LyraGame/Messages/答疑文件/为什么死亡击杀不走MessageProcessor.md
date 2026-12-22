# 为什么「死亡 / 击杀」不走 MessageProcessor——以及这三个为什么单独用它

> 问题：为什么不监听别的消息，比如击杀、死亡？它们和「伤害 / 淘汰」的区别是什么？为什么就这三个（Assist / ElimChain / ElimStreak）单独继承 `UGameplayMessageProcessor`？
> 一句话：**项目里根本没有「死亡消息」和「击杀消息」这两个独立频道**——「击杀」在 Lyra 里就叫 `Lyra.Elimination.Message`（淘汰消息），三个处理器已经在听了；「死亡」走的是 GAS 事件 + C++ 委托（`OnDeathStarted` / `OnDeathFinished`），只跟死掉的 Actor 自己有关，不需要全局消息总线。MessageProcessor 这套只用给「服务端一份、要听所有人的消息、还要再派生新消息」的统计器。

---

## 一、先对齐名词：Lyra 里「击杀 / 死亡」分别是什么

| 你说的 | Lyra 里对应的东西 | 机制 | 在哪定义 |
|---|---|---|---|
| 击杀 | **`Lyra.Elimination.Message`**（淘汰消息） | 消息子系统频道 | `LyraHealthComponent.cpp:22,172` |
| 死亡 | **`GameplayEvent.Death`** + `ULyraHealthComponent::OnDeathStarted / OnDeathFinished` | GAS 能力触发 + C++ 动态委托 | `LyraGameplayAbility_Death.cpp:26`、`LyraHealthComponent.h:99,103` |
| 濒死/扣血到 0 | `ULyraHealthSet::OnOutOfHealth` | C++ 委托 | `LyraHealthSet.cpp:178` |
| 受伤 | `Lyra.Damage.Message` | 消息子系统频道 | `LyraHealthSet.cpp:19,134` |

**「击杀」和「淘汰」是同一个东西**——淘汰消息一广播就说明有人被打死了（Health ≤ 0），`Instigator` 就是击杀者、`Target` 就是死者。所以不需要单独再开一个「击杀频道」：三个处理器监听 `Lyra.Elimination.Message` 就是在监听击杀。

**「死亡」在 Lyra 里压根不是消息**，它是另一套机制（见下一节）。

---

## 二、「死亡」为什么不用消息子系统

### 1. 死亡事件的天然形态：只和「死掉的那个人」有关

死亡发生时的链路（全在死者的 ASC / Actor 上）：

```
属性 Health 被打到 <= 0
  → ULyraHealthSet::PostGameplayEffectExecute（LyraHealthSet.cpp:176-179）
       if ((GetHealth() <= 0.0f) && !bOutOfHealth)
           OnOutOfHealth.Broadcast(Instigator, Causer, &Data.EffectSpec, Magnitude, ...)
  → ULyraHealthComponent::HandleOutOfHealth（绑定在 LyraHealthComponent.cpp:80）
       ├─ 发 GameplayEvent.Death（只发给死者的 ASC：AbilitySystemComponent->HandleGameplayEvent）
       │     → 触发死者身上的 ULyraGameplayAbility_Death（StartDeath / FinishDeath）
       │     → 再回到 HealthComponent：StartDeath() 广播 OnDeathStarted、FinishDeath() 广播 OnDeathFinished
       └─ 广播 Lyra.Elimination.Message（给消息子系统，全局）
```

同一时刻，Lyra 分了两条路：

| | 走哪个机制 | 谁能收到 |
|---|---|---|
| 死者「自己」要做的反应（播死亡动画、关武器、变死亡状态、禁止输入…） | GAS 事件 `GameplayEvent.Death` → `OnDeathStarted` / `OnDeathFinished` 委托 | **只有挂了这个委托的、跟这个 Actor 相关的对象**（`ALyraCharacter`、`ULyraWeaponInstance` 等） |
| 「谁杀了谁」给全局系统统计（协助、连杀、计分、通知条） | 消息子系统 `Lyra.Elimination.Message` | 任何注册了这个频道的监听者 |

`ALyraCharacter` 和 `ULyraWeaponInstance` 都用 `AddDynamic` 直接绑定：

- `LyraCharacter.cpp:69-70`：`HealthComponent->OnDeathStarted.AddDynamic(this, &ThisClass::OnDeathStarted)` / `OnDeathFinished`
- `LyraWeaponInstance.cpp:30`：`OnDeathStarted.AddDynamic(this, &ThisClass::OnDeathStarted)`

**这些都是「谁死了就处理谁」的本地反应**，委托天然只通知绑定者、立刻同步、零中转。开一条消息频道反而多一层广播 + 注册 + 退订。

### 2. 更硬的限制：`GameplayEvent` 只在自己 ASC 里广播，全局统计器听不到

`AbilitySystemComponent->HandleGameplayEvent(Payload.EventTag, &Payload)`（`LyraHealthComponent.cpp:166`）是**单个 AbilitySystemComponent 内部**的事件派发——只有死者的 ASC 能收到，别的玩家、服务端全局对象、GameState 上的组件都**收不到**。所以它根本不能当全局通知用。想全局统计，只能靠 `UGameplayMessageSubsystem`（GameInstance 级别的路由器）。

---

## 三、消息子系统里到底有哪些频道（全量）

C++ 里调过 `BroadcastMessage` / 定义过频道的只有这些：

| 频道 | 广播方 | 监听方（C++） |
|---|---|---|
| `Lyra.Damage.Message` | `LyraHealthSet.cpp:144` | `AssistProcessor`、`LyraDamageLogDebuggerComponent` |
| `Lyra.Elimination.Message` | `LyraHealthComponent.cpp:181` | `AssistProcessor`、`ElimChainProcessor`、`ElimStreakProcessor` |
| `Lyra.Assist.Message` | `AssistProcessor.cpp:64` | 无 C++（蓝图 `B_ShooterGameScoring_Base`） |
| `Lyra.ShooterGame.Accolade.EliminationChain` 等 | `ElimChainProcessor.cpp:53` | 无 C++（蓝图） |
| `Lyra.ShooterGame.Accolade.EliminationStreak` 等 | `ElimStreakProcessor.cpp:42` | 无 C++（蓝图） |
| `Lyra.AddNotification.Message` | 蓝图（`B_AccoladeRelay` / `B_EliminationFeedRelay`） | `LyraAccoladeHostWidget.cpp:24` |
| `Lyra.QuickBar.Message.SlotsChanged` / `ActiveIndexChanged` | `LyraQuickBarComponent.cpp:212,222` | 无 C++（蓝图 HUD） |
| `Lyra.Inventory.Message.StackChanged` | `LyraInventoryManagerComponent.cpp:77` | 无 C++（蓝图 HUD） |
| `Ability.UserFacingSimpleActivateFail.Message` / `Ability.PlayMontageOnActivateFail.Message` | `LyraGameplayAbility.cpp:117,130` | 无 C++（蓝图） |
| `Ability.Interaction.Duration.Message` | `LyraGameplayAbility_Interact.cpp` | 无 C++（蓝图） |

**结论**：没有「死亡频道」、没有「击杀频道」——「击杀」就是淘汰消息；其余频道要么是 UI/交互这类只给蓝图听的，要么是「数据变化通知」。
「死亡」相关的 `GameplayEvent.Death` 和 `OnDeathStarted/Finished` 压根不在消息子系统里。

---

## 四、为什么就这三个继承 `UGameplayMessageProcessor`

### 1. 它们的共同点：全是「服务端一份、跨玩家、有状态、还要再派生新消息」

| 处理器 | 要听谁的 | 要存什么状态 | 听完还要干什么 |
|---|---|---|---|
| `UAssistProcessor` | **所有玩家**的伤害 + 淘汰 | `DamageHistory[死者][攻击者] += 伤害` | 淘汰时给别人广播 `Lyra.Assist.Message` |
| `UElimChainProcessor` | **所有玩家**的淘汰 | `PlayerChainHistory[击杀者] = {上次时间, 链计数}` | 命中连杀链就广播新消息 |
| `UElimStreakProcessor` | **所有玩家**的淘汰 | `PlayerStreakHistory[击杀者] = 击杀数` | 命中连杀就广播新消息；杀人者死了清零 |

三个特征凑在一起：

| 特征 | 为什么必须「全局一份」而不是挂在每个角色身上 |
|---|---|
| 要听**所有人**的消息 | 如果是角色身上的组件，只能用每个角色自己的 ASC 事件，听不到别人的伤害/淘汰 |
| 要存**跨玩家**的账 | `DamageHistory` 的 key 是「被打者」，value 是「每个打过他的人」；连杀是「某个玩家连续几次」——都不是「自己身上」状态 |
| 要**再广播**新消息 | 协助/连杀消息本身又是下游（计分蓝图、HUD）要监听的频道——形成一个消息链 |

所以它们被 `GameFeatureAction_AddComponents` 挂到**服务端 `GameState`** 上（`EAS_BasicShooterAcolades` 资产里 `ActorClass=/Script/Engine.GameStateBase`，`ComponentClass=/Script/ShooterCoreRuntime.AssistProcessor` 等），全服只有一份。这正是基类注释写的 `spawned on the server once (not per player)`。

### 2. 为什么基类要专门做 `UGameplayMessageProcessor`

看基类干的三件事（`GameplayMessageProcessor.cpp`）：

| 基类能力 | 解决什么 |
|---|---|
| `BeginPlay()` 自动调 `StartListening()` | 派生类只写「订阅哪些频道」，不用管什么时候订阅 |
| `AddListenerHandle(&&)` + `EndPlay()` 统一 `UnregisterListener` | 派生类注册时把句柄交上来，组件销毁时自动全部退订，**不会忘、不会漏** |
| `GetServerTime()` | 连杀判定要服务器时间（`ChainTimeLimit` 4.5 秒），直接从 `GameState` 拿 |

如果直接写一个「普通 ActorComponent」，每个处理器都得重复写 `BeginPlay` 注册、`EndPlay` 遍历退订——基类就是把这段样板抽掉。

### 3. 为什么别的东西**不用** MessageProcessor

| 消费者 | 为什么不继承 `UGameplayMessageProcessor` | 它自己怎么听 |
|---|---|---|
| `ALyraCharacter` / `ULyraWeaponInstance`（死亡反应） | 只跟自己有关、要立刻反应、不需要跨玩家状态 | `OnDeathStarted.AddDynamic(this, ...)` 直接绑委托 |
| `ULyraAccoladeHostWidget`（通知 UI） | 是 **Widget**，每个玩家自己一个，生命周期跟着 `NativeConstruct/NativeDestruct` 走；不是服务端组件 | `RegisterListener(TAG_Lyra_AddNotification_Message, this, ...)` 直接调，自己管退订（`LyraAccoladeHostWidget.cpp:24,30`） |
| `ULyraDamageLogDebuggerComponent`（DPS 调试） | 只统计「自己」被打的伤害（`Payload.Target == GetOwner()`），挂在角色自己身上即可；不是全局统计 | `BeginPlay` 里 `RegisterListener`、`EndPlay` 里 `UnregisterListener`（`LyraDamageLogDebuggerComponent.cpp:26,32`），一个句柄手写两行就行 |
| 蓝图（计分 `B_ShooterGameScoring_Base`、淘汰信息条 `B_EliminationFeedRelay`、HUD 快捷栏等） | 蓝图不是组件继承体系，用不了 C++ 基类 | `AsyncAction_ListenForGameplayMessage` 节点，自带订阅/取消 |

**规律**：MessageProcessor 是给「服务端全局、多频道、有状态、要派生新消息」的**消息聚合器**准备的；单点本地反应（委托）、UI（Widget）、单句柄小监听（手写两行）、蓝图（异步节点）都各走各的路。

---

## 五、一张表总结区别

| | 死亡（`GameplayEvent.Death` / `OnDeathStarted`） | 淘汰（`Lyra.Elimination.Message`） | 伤害（`Lyra.Damage.Message`） |
|---|---|---|---|
| 谁发出 | 死者的 ASC + `ULyraHealthComponent` | `ULyraHealthComponent::HandleOutOfHealth`（服务端） | `ULyraHealthSet::PostGameplayEffectExecute`（服务端） |
| 通道 | GAS 事件 + C++ 委托（点对点） | 消息子系统（全局） | 消息子系统（全局） |
| 能通知到 | 只通知绑了委托的、跟这个 Actor 相关的对象 | 任何注册监听的人 | 任何注册监听的人 |
| 谁在听 | `ALyraCharacter`、`ULyraWeaponInstance` | 三个 MessageProcessor | `UAssistProcessor`、`ULyraDamageLogDebuggerComponent` |
| 需要跨玩家状态吗 | 不需要 | 需要（连杀链 / 连击 / 协助统计） | 需要（协助累计伤害） |
| 要不要再发出新消息 | 不发 | 发（协助 / 连杀消息） | 不发 |

---

## 六、一句话记住

> **「击杀」就是淘汰消息（`Lyra.Elimination.Message`），这三个处理器已经在听；「死亡」不是消息，是 GAS 事件 + `OnDeathStarted/Finished` 委托，只和死掉的人自己有关，也传不到别人那边（`HandleGameplayEvent` 只在自己的 ASC 里广播）。**
> 只有这三个继承 `UGameplayMessageProcessor`，因为只有它们同时满足：**服务端一份、听所有人的消息、要存跨玩家状态、还要再广播派生消息**——基类正好包办「一次生成 + 自动订阅 + 自动退订 + 服务器时间」。

---

## 依据清单

- `Source\LyraGame\Character\LyraHealthComponent.cpp:22,80,148-182,235-277` —— `Lyra.Elimination.Message` 广播 + `OnDeathStarted/Finished` 触发
- `Source\LyraGame\Character\LyraHealthComponent.h:21-31,98-103,129-130` —— `ELyraDeathState`、两个死亡委托
- `Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.cpp:19,134,176-179` —— `Lyra.Damage.Message` 广播 + `OnOutOfHealth` 触发
- `Source\LyraGame\AbilitySystem\Abilities\LyraGameplayAbility_Death.cpp:26,70-90` —— `GameplayEvent.Death` 触发 `StartDeath/FinishDeath`
- `Source\LyraGame\Character\LyraCharacter.cpp:69-70,339-369` —— `ALyraCharacter` 绑定死亡委托
- `Source\LyraGame\Weapons\LyraWeaponInstance.cpp:30,135` —— `ULyraWeaponInstance` 绑定 `OnDeathStarted`
- `Source\LyraGame\Messages\GameplayMessageProcessor.cpp:10-30,46-56` —— 基类生命周期 + `GetServerTime`
- `Source\LyraGame\Messages\GameplayMessageProcessor.h:14-24` —— 注释：`spawned on the server once (not per player)`
- `Plugins\GameFeatures\ShooterCore\Source\ShooterCoreRuntime\Private\MessageProcessors\AssistProcessor.cpp:12-73` —— 协助处理器
- `Plugins\...\ElimChainProcessor.cpp:13-58`、`ElimStreakProcessor.cpp:13-52` —— 连杀链 / 连击处理器
- `Source\LyraGame\Weapons\LyraDamageLogDebuggerComponent.cpp:26,32` —— 单句柄监听不继承基类的反例
- `Plugins\...\Accolades\LyraAccoladeHostWidget.cpp:24,30` —— Widget 自己订阅退订的反例
- `Plugins\...\ShooterCore\Content\Accolades\EAS_BasicShooterAcolades.uasset` —— `ActorClass=GameStateBase`、`ComponentClass=AssistProcessor` 等
- 全量频道扫描：`BroadcastMessage(` 调用点见 `LyraGameplayAbility.cpp:117,130`、`LyraGameplayAbility_Reset.cpp:52`、`LyraHealthSet.cpp:144`、`LyraHealthComponent.cpp:181`、`LyraQuickBarComponent.cpp:212,222`、`LyraInventoryManagerComponent.cpp:77`、`GameState.cpp:107`、`PlayerState.cpp:297`、`AssistProcessor.cpp:64`、`ElimChainProcessor.cpp:53`、`ElimStreakProcessor.cpp:42`；无 `Death` / `Kill` 频道

**相关**：`GameplayMessageProcessor哪里用到.md`、`三个MessageProcessor为什么只监听这些频道.md`、`LyraVerbMessage哪里用到.md`