# 三个 MessageProcessor 为什么只监听这些频道（附 `UAssistProcessor` 全流程）

> 问题：为什么 `UAssistProcessor` 同时监听伤害和淘汰，`UElimChainProcessor` / `UElimStreakProcessor` 只监听淘汰？为什么就检查这几个频道？`UAssistProcessor` 是谁挂上去的、谁触发它、全流程怎么走。
> 一句话：**每个处理器监听什么，只看「它的业务需要什么消息」**——协助要统计伤害、淘汰要算连杀；伤害消息 C++ 里也有别的监听者（`LyraDamageLogDebuggerComponent`）；频道少是因为 C++ 里注册监听的就只有这几个，其余频道的监听方在蓝图里。

---

## 一、先看三个处理器各自监听什么、为什么

| 处理器 | 注册的频道 | 代码行 | 业务目的 |
|---|---|---|---|
| `UAssistProcessor` | `Lyra.Elimination.Message` + `Lyra.Damage.Message` | `AssistProcessor.cpp:19-20` | 协助 = 打过伤害但没打死；所以要**同时**知道「谁打了谁多少伤害」和「谁把谁打死了」 |
| `UElimChainProcessor` | `Lyra.Elimination.Message` | `ElimChainProcessor.cpp:19` | 连杀链只看**淘汰**：两次淘汰间隔是否在 `ChainTimeLimit`（默认 4.5 秒）内 |
| `UElimStreakProcessor` | `Lyra.Elimination.Message` | `ElimStreakProcessor.cpp:19` | 击杀连击只看**淘汰**：连续击杀数 + 自己被杀时清零 |

### 1. `UAssistProcessor` 为什么两个都要

`PlayerAssistDamageTracking` 里存的是「被打者 → 每个攻击者累计伤害」（`AssistProcessor.h:16-24`）：

```cpp
// Tracks the damage done to a player by other players
USTRUCT()
struct FPlayerAssistDamageTracking
{
	GENERATED_BODY()

	// Map of damager to damage dealt
	UPROPERTY(Transient)
	TMap<TObjectPtr<APlayerState>, float> AccumulatedDamageByPlayer;
};
```

- **只有淘汰消息** → 不知道谁打过伤害、打了多少，没法判协助
- **只有伤害消息** → 不知道被打的人是否死了、谁是最后一击，没法结算协助

所以两个频道缺一不可：
- `OnDamageMessage`（`AssistProcessor.cpp:23-37`）：收到伤害，把 `Payload.Magnitude` 累加进 `DamageHistory[TargetPS][InstigatorPS]`
- `OnEliminationMessage`（`AssistProcessor.cpp:40-73`）：收到淘汰，遍历 `DamageHistory[TargetPS]`，凡是 `AssistPS != Payload.Instigator`（不是击杀者）的人，各发一条 `Verb = "Lyra.Assist.Message"` 的 `FLyraVerbMessage`

### 2. 连杀链 / 连击为什么只监听淘汰

`UElimChainProcessor`（`ElimChainProcessor.cpp:22-58`）：

```cpp
void UElimChainProcessor::OnEliminationMessage(FGameplayTag Channel, const FLyraVerbMessage& Payload)
{
	// Track elimination chains for the attacker (except for self-eliminations)
	if (Payload.Instigator != Payload.Target)
	{
		if (APlayerState* InstigatorPS = Cast<APlayerState>(Payload.Instigator))
		{
			const double CurrentTime = GetServerTime();

			FPlayerElimChainInfo& History = PlayerChainHistory.FindOrAdd(InstigatorPS);
			const bool bStreakReset = (History.LastEliminationTime == 0.0) || (History.LastEliminationTime + ChainTimeLimit < CurrentTime);
			...
```

**逐行解释**：

| 行 | 解释 |
|---|---|
| `Payload.Instigator != Payload.Target` | 自杀不算连杀 |
| `Cast<APlayerState>(Payload.Instigator)` | 只统计击杀者是 PlayerState 的情况 |
| `GetServerTime()` | 基类 `UGameplayMessageProcessor::GetServerTime()`，拿 `GameState->GetServerWorldTimeSeconds()` |
| `History.LastEliminationTime + ChainTimeLimit < CurrentTime` | 距上次淘汰超过 4.5 秒就重置链计数 |
| 命中 `ElimChainTags.Find(ChainCounter)` | 用对应标签发一条新的 `FLyraVerbMessage` |

`UElimStreakProcessor`（`ElimStreakProcessor.cpp:22-52`）同理：只看淘汰，击杀者 `StreakCount++`，命中 `ElimStreakTags` 就广播；`Payload.Target` 是被杀者，从 `PlayerStreakHistory` 里删掉（死亡清零连击）。

**它们不需要伤害数据**——伤害消息对它们没有可用的信息。监听越多，回调越多，白跑。

---

## 二、为什么「就检查这几个」频道

### 1. 注册了什么才监听什么——消息子系统按频道精确匹配

`GameplayMessageSubsystem.h:129-139`：`RegisterListener` 默认 `EGameplayMessageMatch::ExactMatch`。只有注册了某频道的监听者，才会在 `BroadcastMessage(Channel, ...)` 时被回调（`GameplayMessageSubsystem.cpp:85-121` 遍历 `Channel` 及父级标签的 `ListenerMap`）。

所以「能被这三个处理器检查到的频道」= 「它们自己在 `StartListening()` 里注册的频道」，就 3 个：

| 频道 | 谁广播（发布者） | 谁监听（订阅者） |
|---|---|---|
| `Lyra.Damage.Message` | `ULyraHealthSet::PostGameplayEffectExecute`（`LyraHealthSet.cpp:133-144`） | `UAssistProcessor::OnDamageMessage`、`ULyraDamageLogDebuggerComponent::OnDamageMessage` |
| `Lyra.Elimination.Message` | `ULyraHealthComponent::HandleOutOfHealth`（`LyraHealthComponent.cpp:171-181`） | `UAssistProcessor::OnEliminationMessage`、`UElimChainProcessor::OnEliminationMessage`、`UElimStreakProcessor::OnEliminationMessage` |
| `Lyra.Assist.Message` | `UAssistProcessor::OnEliminationMessage`（`AssistProcessor.cpp:53-64`） | **没有 C++ 监听者**；蓝图 `B_ShooterGameScoring_Base` 里有 `ListenForGameplayMessages(Channel=Lyra.Assist.Message)` |

### 2. 频道标签是怎么定义的（注意是各自 `UE_DEFINE_GAMEPLAY_TAG_STATIC`）

三个文件各自用字符串定义同名标签（同名字符串注册的是同一个 `FGameplayTag`）：

| 文件 | 行 | 标签 |
|---|---|---|
| `LyraHealthSet.cpp` | `:19` | `TAG_Lyra_Damage_Message = "Lyra.Damage.Message"` |
| `LyraHealthComponent.cpp` | `:22` | `TAG_Lyra_Elimination_Message = "Lyra.Elimination.Message"` |
| `AssistProcessor.cpp` | `:12-14` | 三个都定义：`Lyra.Elimination.Message` / `Lyra.Damage.Message` / `Lyra.Assist.Message` |
| `ElimChainProcessor.cpp` | `:13` | `ElimChain::TAG_Lyra_Elimination_Message = "Lyra.Elimination.Message"` |
| `ElimStreakProcessor.cpp` | `:13` | `ElimStreak::TAG_Lyra_Elimination_Message = "Lyra.Elimination.Message"` |

只要字符串一样，就是同一个频道。`Lyra.Assist.Message` 只出现在 `AssistProcessor.cpp`（广播方），所以没人 C++ 监听它。

### 3. 其它频道为什么不在 C++ 这三个里

项目里其实还有别的消息频道（`Lyra.AddNotification.Message`、`ShooterGame.ControlPoint.Captured.Message`、`Lyra.QuickBar.Message.*`、`Lyra.Inventory.Message.StackChanged`、`Ability.SimpleFailureMessage` 等），但它们的**监听者不在 C++ 的这三个 MessageProcessor 里**：

| 频道 | 广播方（C++） | 监听方 |
|---|---|---|
| `Lyra.AddNotification.Message` | 蓝图 `B_AccoladeRelay` / `B_EliminationFeedRelay` 等 | C++ `ULyraAccoladeHostWidget::NativeConstruct`（`LyraAccoladeHostWidget.cpp:24`，直接调 `RegisterListener`，不是 `UGameplayMessageProcessor` 派生类） |
| `ShooterGame.ControlPoint.Captured.Message` | 蓝图/控制点系统 | 蓝图 |
| `Lyra.QuickBar.Message.*` | `LyraQuickBarComponent.cpp:212,222` | 蓝图（HUD） |
| `Lyra.Inventory.Message.StackChanged` | `LyraInventoryManagerComponent.cpp:77` | 蓝图（HUD） |

`UGameplayMessageProcessor` 只是给「服务端一次生成、做消息聚合 / 转发（如连杀、协助）」这类处理器用的基类，不是万能的。所以 C++ 里继承它的只有这三个，频道加起来也少。

---

## 三、`UAssistProcessor` 全流程

### 0. 它是什么、谁挂它、挂在哪

- 类：`UAssistProcessor : public UGameplayMessageProcessor`（`AssistProcessor.h:28`），`UCLASS()`，无 `Blueprintable`，纯 C++ 组件；头文件里**没写 `LYRAGAME_API`**——它跟 ShooterCore 同模块，由插件内部使用
- 它**怎么被创建**：C++ 里没有任何 `NewObject` / `CreateDefaultSubobject` 构造它——靠**资产配置**：
  - 资产：`Plugins\GameFeatures\ShooterCore\Content\Accolades\EAS_BasicShooterAcolades.uasset`（`ULyraExperienceActionSet`）
  - 里面有一个 `UGameFeatureAction_AddComponents` 动作，组件条目是：

| 字段 | 值（从资产里读到的字符串） |
|---|---|
| `ActorClass` | `/Script/Engine.GameStateBase` |
| `ComponentClass` | `/Script/ShooterCoreRuntime.AssistProcessor`（C++ 类） |
| 其他组件 | `B_AccoladeRelay_C`、`B_ElimChainProcessor_C`、`B_ElimStreakProcessor_C`（蓝图子类） |
| Server bundle | `B_ElimChainProcessor`、`B_ElimStreakProcessor`、`AssistProcessor`、`B_AccoladeRelay` |
| Client bundle | **只有** `B_AccoladeRelay`（AssistProcessor 不在客户端加载） |

  - 这个 ActionSet 被体验资产 `B_ShooterGame_Elimination`（还有 ControlPoints / Perf）引用；体验加载时 `LyraExperienceManagerComponent.cpp:320-343` 遍历 `ActionSet->Actions` 调 `OnGameFeatureActivating`
  - `UGameFeatureAction_AddComponents::AddToWorld`（引擎 `GameFeatureAction_AddComponents.cpp:126-132`）对每条组件条目调用 `GFCM->AddComponentRequest(ActorClass, ComponentClass, ...)`
  - 结果是：**服务器上的 `AGameStateBase`（实际是 `ALyraGameState`）被挂上一份 `UAssistProcessor` 组件**——服务端一份，不随玩家数量创建（和基类注释 `spawned on the server once (not per player)` 一致）

### 1. 启动：`BeginPlay` → `StartListening`

`GameplayMessageProcessor.cpp:10-15`：

```cpp
void UGameplayMessageProcessor::BeginPlay()
{
	Super::BeginPlay();

	StartListening();
}
```

`AssistProcessor.cpp:16-21`：

```cpp
void UAssistProcessor::StartListening()
{
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
	AddListenerHandle(MessageSubsystem.RegisterListener(TAG_Lyra_Elimination_Message, this, &ThisClass::OnEliminationMessage));
	AddListenerHandle(MessageSubsystem.RegisterListener(TAG_Lyra_Damage_Message, this, &ThisClass::OnDamageMessage));
}
```

**逐行解释**：

| 行 | 解释 |
|---|---|
| `Super::BeginPlay()` | 组件 `BeginPlay`（GameState 上） |
| `StartListening()` | 虚函数，调到 `UAssistProcessor` 重写的版本 |
| `UGameplayMessageSubsystem::Get(this)` | 拿 GameInstanceSubsystem 的消息路由器 |
| `RegisterListener(频道, this, &回调)` | 注册 `FGameplayMessageListenerHandle`，绑到本组件（内部用 `TWeakObjectPtr`） |
| `AddListenerHandle(...)` | 交给基类存进 `ListenerHandles`，`EndPlay` 自动统一退订 |

### 2. 触发点 A：玩家受伤 → `Lyra.Damage.Message`

```
GE 伤害生效（例如 LyraDamageExecution 输出 Damage 属性）
  → ULyraHealthSet::PostGameplayEffectExecute（LyraHealthSet.cpp:108）
       Data.EvaluatedData.Attribute == GetDamageAttribute()
       Data.EvaluatedData.Magnitude > 0
       FLyraVerbMessage Message
       Message.Verb = "Lyra.Damage.Message"
       Message.Instigator = EffectContext.GetEffectCauser()
       Message.Target = GetOwningActor()          ← 被打者（Pawn/Actor）
       Message.InstigatorTags / TargetTags = ...
       Message.Magnitude = 伤害值
       UGameplayMessageSubsystem::Get(GetWorld()).BroadcastMessage(Message.Verb, Message)
  → UGameplayMessageSubsystem::BroadcastMessageInternal（.cpp:65）
       ListenerMap.Find("Lyra.Damage.Message") → 逐个回调
  → UGameplayMessageSubsystem::RegisterListener 的 λ（.h:151-163）
       WeakObject.Get() 有效 → (StrongObject->*Function)(Channel, Payload)
  → UAssistProcessor::OnDamageMessage（AssistProcessor.cpp:23）
```

`OnDamageMessage`（`AssistProcessor.cpp:23-37`）：

```cpp
void UAssistProcessor::OnDamageMessage(FGameplayTag Channel, const FLyraVerbMessage& Payload)
{
	if (Payload.Instigator != Payload.Target)
	{
		if (APlayerState* InstigatorPS = ULyraVerbMessageHelpers::GetPlayerStateFromObject(Payload.Instigator))
		{
			if (APlayerState* TargetPS = ULyraVerbMessageHelpers::GetPlayerStateFromObject(Payload.Target))
			{
				FPlayerAssistDamageTracking& Damage = DamageHistory.FindOrAdd(TargetPS);
				float& DamageTotalFromTarget = Damage.AccumulatedDamageByPlayer.FindOrAdd(InstigatorPS);
				DamageTotalFromTarget += Payload.Magnitude;
			}
		}
	}
}
```

**逐行解释**：

| 行 | 解释 |
|---|---|
| `Payload.Instigator != Payload.Target` | 自己打自己不算 |
| `GetPlayerStateFromObject(Payload.Instigator)` | `Instigator` 是因果 Actor（可能不是 PlayerState），工具函数换成 `APlayerState` |
| `GetPlayerStateFromObject(Payload.Target)` | 被打方也换 `APlayerState` |
| `DamageHistory.FindOrAdd(TargetPS)` | key 是**被打者**的 `PlayerState` |
| `DamageHistory[TargetPS].AccumulatedDamageByPlayer.FindOrAdd(InstigatorPS)` | value 里再按**攻击者**的 `PlayerState` 分桶 |
| `+= Payload.Magnitude` | 累加伤害；`Magnitude` 来自健康集广播时填的 `Data.EvaluatedData.Magnitude` |

> 注意：这里**不判断是否致死**，也不判断是否敌人——只记账。

### 3. 触发点 B：玩家死亡 → `Lyra.Elimination.Message`

```
伤害把 Health 打到 <= 0
  → ULyraHealthSet::PostGameplayEffectExecute 末尾（LyraHealthSet.cpp:176-179）
       if ((GetHealth() <= 0.0f) && !bOutOfHealth)
           OnOutOfHealth.Broadcast(Instigator, Causer, &Data.EffectSpec, Magnitude, HealthBefore, GetHealth());
  → ULyraHealthComponent::HandleOutOfHealth（绑定在 LyraHealthComponent.cpp:80）
       #if WITH_SERVER_CODE
       FLyraVerbMessage Message
       Message.Verb = "Lyra.Elimination.Message"
       Message.Instigator = DamageInstigator
       Message.Target = ULyraVerbMessageHelpers::GetPlayerStateFromObject(AbilitySystemComponent->GetAvatarActor())
       Message.InstigatorTags / TargetTags = ...
       UGameplayMessageSubsystem::Get(GetWorld()).BroadcastMessage(Message.Verb, Message)
  → UAssistProcessor::OnEliminationMessage（AssistProcessor.cpp:40）
```

`OnEliminationMessage`（`AssistProcessor.cpp:40-73`）：

```cpp
void UAssistProcessor::OnEliminationMessage(FGameplayTag Channel, const FLyraVerbMessage& Payload)
{
	if (APlayerState* TargetPS = Cast<APlayerState>(Payload.Target))
	{
		// Grant an assist to each player who damaged the target but wasn't the instigator
		if (FPlayerAssistDamageTracking* DamageOnTarget = DamageHistory.Find(TargetPS))
		{
			for (const auto& KVP : DamageOnTarget->AccumulatedDamageByPlayer)
			{
				if (APlayerState* AssistPS = KVP.Key)
				{
					if (AssistPS != Payload.Instigator)
					{
						FLyraVerbMessage AssistMessage;
						AssistMessage.Verb = TAG_Lyra_Assist_Message;
						AssistMessage.Instigator = AssistPS;
						AssistMessage.Target = TargetPS;
						AssistMessage.TargetTags = Payload.TargetTags;
						AssistMessage.ContextTags = Payload.ContextTags;
						AssistMessage.Magnitude = KVP.Value;

						UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
						MessageSubsystem.BroadcastMessage(AssistMessage.Verb, AssistMessage);
					}
				}
			}

			// Clear the damage log for the eliminated player
			DamageHistory.Remove(TargetPS);
		}
	}
}
```

**逐行解释**：

| 行 | 解释 |
|---|---|
| `Cast<APlayerState>(Payload.Target)` | 淘汰消息的 Target 在 `LyraHealthComponent.cpp:175` 里已经被转成 `PlayerState` |
| `DamageHistory.Find(TargetPS)` | 拿这个被打者累计的伤害表；没被打过就什么也不做 |
| 遍历 `AccumulatedDamageByPlayer` | 每个打过他的人 |
| `AssistPS != Payload.Instigator` | 排除击杀者本人（击杀者不算协助） |
| 造 `AssistMessage` | 新 `FLyraVerbMessage`：`Verb = "Lyra.Assist.Message"`，`Instigator = 协助者`，`Target = 死亡者`，`TargetTags/ContextTags` 沿用淘汰消息，`Magnitude = 该人对死者的累计伤害` |
| `BroadcastMessage(AssistMessage.Verb, AssistMessage)` | 用新频道广播出去 |
| `DamageHistory.Remove(TargetPS)` | 结算完清掉这个被打者的记录（下次复活重新计） |

### 4. 下游：谁听 `Lyra.Assist.Message`

- C++ 里**没有**监听者
- 蓝图 `Plugins\GameFeatures\ShooterCore\Content\Game\B_ShooterGameScoring_Base.uasset`（计分基类）里有 `AsyncAction_ListenForGameplayMessage`，监听 `Lyra.Elimination.Message` 和 `Lyra.Assist.Message`，把 `ShooterGame.Score.Eliminations` / `ShooterGame.Score.Assists` 这两个标签对应的分数加起来（资产里字符串实测）

### 5. 销毁：`EndPlay` → 自动退订

`GameplayMessageProcessor.cpp:17-30`：

```cpp
void UGameplayMessageProcessor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	StopListening();

	// Remove any listener handles
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
	for (FGameplayMessageListenerHandle& Handle : ListenerHandles)
	{
		MessageSubsystem.UnregisterListener(Handle);
	}
	ListenerHandles.Empty();
}
```

- `UAssistProcessor` 没重写 `StopListening`（基类是空实现）
- 基类把 `ListenerHandles`（两个句柄：淘汰 + 伤害）逐个 `UnregisterListener` 再清空

### 6. 一张图串起来

```
【加载阶段（资产驱动）】
B_ShooterGame_Elimination（体验）
  └─ ActionSets 里的 EAS_BasicShooterAcolades
       └─ GameFeatureAction_AddComponents
            ├─ ActorClass = GameStateBase
            └─ ComponentClass = /Script/ShooterCoreRuntime.AssistProcessor（仅 Server）
                 │
                 ▼
        服务器上的 ALyraGameState 挂上 UAssistProcessor
          → BeginPlay() → StartListening()
               ├─ RegisterListener("Lyra.Elimination.Message") → OnEliminationMessage
               └─ RegisterListener("Lyra.Damage.Message")      → OnDamageMessage

【运行阶段】
[伤害] GE → LyraHealthSet::PostGameplayEffectExecute
          → BroadcastMessage("Lyra.Damage.Message", Message)
          → OnDamageMessage → DamageHistory[TargetPS][InstigatorPS] += Magnitude

[死亡] Health <= 0 → OnOutOfHealth
          → LyraHealthComponent::HandleOutOfHealth
          → BroadcastMessage("Lyra.Elimination.Message", Message)
          → OnEliminationMessage
               → 遍历 DamageHistory[TargetPS]，排除击杀者
               → 每个协助者 BroadcastMessage("Lyra.Assist.Message", AssistMessage)
               → DamageHistory.Remove(TargetPS)

[计分] 蓝图 B_ShooterGameScoring_Base 监听 "Lyra.Assist.Message"
          → 给 ShooterGame.Score.Assists 加分

[结束] EndPlay → StopListening → 统一 UnregisterListener 两个句柄
```

---

## 四、一句话记住

> 每个处理器监听什么只看业务：**协助要「伤害 + 淘汰」两份数据；连杀链 / 连击只要「淘汰」**。
> C++ 里能查到的监听频道只有这三个，是因为 `RegisterListener` 精确匹配、只有注册了才收到；其它频道（通知、控制点、快捷栏、背包）的监听在蓝图里或不在 `GameplayMessageProcessor` 派生类里。
> `UAssistProcessor` 由 `EAS_BasicShooterAcolades` 资产通过 `GameFeatureAction_AddComponents` 挂到服务端 `GameState` 上；`BeginPlay` 注册两个监听；伤害消息累计 `DamageHistory`，淘汰消息结算协助并广播 `Lyra.Assist.Message`，由 `B_ShooterGameScoring_Base` 蓝图监听加分。

---

## 依据清单

- `Plugins\GameFeatures\ShooterCore\Source\ShooterCoreRuntime\Private\MessageProcessors\AssistProcessor.cpp:12-37,40-73`、`Public\MessageProcessors\AssistProcessor.h:15-43` —— 协助处理器代码
- `Plugins\...\ElimChainProcessor.cpp:13,16-58`、`ElimChainProcessor.h:15-48` —— 连杀链处理器
- `Plugins\...\ElimStreakProcessor.cpp:13,16-52`、`ElimStreakProcessor.h:15-35` —— 连击处理器
- `Source\LyraGame\Messages\GameplayMessageProcessor.cpp:10-30`、`.h:23-43` —— 基类生命周期与退订
- `Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.cpp:19,108,128-145,176-179` —— `Lyra.Damage.Message` 广播
- `Source\LyraGame\Character\LyraHealthComponent.cpp:22,80,148-182` —— `Lyra.Elimination.Message` 广播
- `Source\LyraGame\Weapons\LyraDamageLogDebuggerComponent.cpp:26,84` —— `Lyra.Damage.Message` 的另一个 C++ 监听者
- `Plugins\GameplayMessageRouter\Source\GameplayMessageRuntime\Public\GameFramework\GameplayMessageSubsystem.h:129-163`、`Private\...\GameplayMessageSubsystem.cpp:65-122,147-159` —— 频道精确匹配 + 回调分发
- `Source\LyraGame\GameModes\LyraExperienceManagerComponent.cpp:308-343` —— 体验加载激活 ActionSet 的 Actions
- `D:\ue5\Epic Games\UE_5.6\Engine\Plugins\Runtime\GameFeatures\Source\GameFeatures\Public\GameFeatureAction_AddComponents.h:24-50,60-82`、`Private\GameFeatureAction_AddComponents.cpp:126-132` —— 按 ActorClass/ComponentClass 挂组件
- 资产 `Plugins\GameFeatures\ShooterCore\Content\Accolades\EAS_BasicShooterAcolades.uasset` —— `ActorClass=GameStateBase`，`ComponentClass=/Script/ShooterCoreRuntime.AssistProcessor` / `B_AccoladeRelay_C` / `B_ElimChainProcessor_C` / `B_ElimStreakProcessor_C`，Server/Client bundle
- 资产 `Plugins\GameFeatures\ShooterCore\Content\Experiences\B_ShooterGame_Elimination.uasset` —— 引用 `EAS_BasicShooterAcolades`
- 资产 `Plugins\GameFeatures\ShooterCore\Content\Game\B_ShooterGameScoring_Base.uasset` —— 监听 `Lyra.Elimination.Message` 与 `Lyra.Assist.Message`

**相关**：`GameplayMessageProcessor哪里用到.md`（基类与三个派生类）、`LyraVerbMessage哪里用到.md`（消息结构）、`LyraVerbMessageHelpers哪里用到.md`（`GetPlayerStateFromObject`）
