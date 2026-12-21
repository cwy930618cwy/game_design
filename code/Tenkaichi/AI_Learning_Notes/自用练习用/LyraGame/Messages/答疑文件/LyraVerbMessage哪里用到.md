# `LyraVerbMessage.h` 哪里用到

> 这个文件只定义一个结构体 `FLyraVerbMessage` ——「谁（Instigator）对谁（Target）做了什么（Verb），带两边标签和数值」的通用消息。
> 一句话：**它是全项目的「玩法消息标准格式」——`LyraHealthSet` / `LyraHealthComponent` 造它，`GameState` / `PlayerState` / `FLyraVerbMessageReplication` 把它发给客户端，`DamageLogDebugger` 和 ShooterCore 的三个 MessageProcessor 监听它**；它自己的 `ToString()` 实现放在 `LyraVerbMessageHelpers.cpp` 里（本文件没有配对的 `.cpp`）。

---

## 一、这个文件是什么（快速过）

`Messages\LyraVerbMessage.h:10-39`：

```cpp
USTRUCT(BlueprintType)
struct FLyraVerbMessage
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTag Verb;

	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	TObjectPtr<UObject> Instigator = nullptr;

	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	TObjectPtr<UObject> Target = nullptr;

	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTagContainer InstigatorTags;

	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTagContainer TargetTags;

	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTagContainer ContextTags;

	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	double Magnitude = 1.0;

	LYRAGAME_API FString ToString() const;
};
```

**逐行解释**：

| 字段 | 类型 | 含义 |
|---|---|---|
| `Verb` | `FGameplayTag` | 动词标签，也是广播时的频道（`Lyra.Damage.Message` / `Lyra.Elimination.Message` / `Lyra.Assist.Message` …） |
| `Instigator` | `TObjectPtr<UObject>` | 发起者；用 `UObject` 而非 `AActor`，能力实例 / 子系统也能当发起者 |
| `Target` | `TObjectPtr<UObject>` | 承受者，同样最宽类型 |
| `InstigatorTags` / `TargetTags` | `FGameplayTagContainer` | 双方此刻身上的 GAS 聚合标签 |
| `ContextTags` | `FGameplayTagContainer` | 事件自身的上下文标签（爆头、暴击之类） |
| `Magnitude` | `double` | 数值（伤害量 / 治疗量 / 连杀数…），默认 1.0 = 发生了一次 |
| `ToString()` | `FString` | 调试串；**声明在 `.h:38`，实现在 `LyraVerbMessageHelpers.cpp:16`** |

> `LyraVerbMessage.h` 没有同名 `.cpp` —— `ToString()` 被塞进了 `LyraVerbMessageHelpers.cpp`。

---

## 二、哪里用到（全部命中）

在 `Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 的 `.h/.cpp/.cs` 里找 `LyraVerbMessage.h` / `FLyraVerbMessage`，按角色分四类：

| 类 | 文件 | 位置 | 干了什么 |
|---|---|---|---|
| **① 造消息（广播方）** | `AbilitySystem\Attributes\LyraHealthSet.cpp` | `:10` include；`:133` 声明 `Message`；`:144` 广播 | 受到伤害时发 `Lyra.Damage.Message` |
| | `Character\LyraHealthComponent.cpp` | `:14` include；`:171` 声明 `Message`；`:181` 广播 | 有人死亡时发 `Lyra.Elimination.Message` |
| | `Plugins\...\MessageProcessors\AssistProcessor.cpp` | `:6` include；`:53` 造 `AssistMessage`；`:64` 广播 | 发 `Lyra.Assist.Message` |
| | `Plugins\...\MessageProcessors\ElimChainProcessor.cpp` | `:6` include；`:45` 造 `ElimChainMessage`；`:53` 广播 | 发连杀链消息 |
| | `Plugins\...\MessageProcessors\ElimStreakProcessor.cpp` | `:6` include；`:34` 造 `ElimStreakMessage`；`:42` 广播 | 发击杀连击消息 |
| **② 收消息（监听方）** | `Weapons\LyraDamageLogDebuggerComponent.cpp` | `:7` include；`:84` `OnDamageMessage` 形参 | 统计每秒伤害 / DPS |
| | `Plugins\...\AssistProcessor.cpp` | `:23` `OnDamageMessage`；`:40` `OnEliminationMessage` | 记录伤害来源，死亡时给协助者发消息 |
| | `Plugins\...\ElimChainProcessor.cpp` | `:22` `OnEliminationMessage` | 连杀链计数 |
| | `Plugins\...\ElimStreakProcessor.cpp` | `:22` `OnEliminationMessage` | 连杀计数 |
| **③ 传输到客户端** | `GameModes\LyraGameState.h` | `:10` 前置声明；`:57` / `:62` 两个 Multicast 形参 | `MulticastMessageToClients`（不可靠）/ `MulticastReliableMessageToClients`（可靠） |
| | `GameModes\LyraGameState.cpp` | `:9` include；`:103` / `:111` 实现 | 客户端收到后在本地 `UGameplayMessageSubsystem::BroadcastMessage` |
| | `Player\LyraPlayerState.h` | `:12` 前置声明；`:127` `ClientBroadcastMessage` 形参 | 只发给单个玩家（`Client, Unreliable`） |
| | `Player\LyraPlayerState.cpp` | `:19` include；`:292` 实现 | 客户端收到后本地重新广播 |
| | `Messages\LyraVerbMessageReplication.h` | `:6` include；`:26` / `:37` Entry 持有 `FLyraVerbMessage`；`:54` `AddMessage`；`:68` `RebroadcastMessage` | FastArray 增量复制消息 |
| | `Messages\LyraVerbMessageReplication.cpp` | `:6` include；`:21` `AddMessage`；`:54` `RebroadcastMessage` | 复制到客户端后重新广播 |
| **④ 转换 / 工具** | `Messages\LyraVerbMessageHelpers.h` | `:10` 前置声明；`:31` / `:34` 两个转换函数形参 | 和 `FGameplayCueParameters` 互转 |
| | `Messages\LyraVerbMessageHelpers.cpp` | `:9` include；`:16` `ToString`；`:68` `VerbMessageToCueParameters`；`:83` `CueParametersToVerbMessage` | `ToString()` 本体也在这里 |

**别处 0 命中**：`Source\LyraEditor`、其余 `LyraGame` 文件里没有出现它。

---

## 三、完整使用版图

```
FLyraVerbMessage（「谁 做了 什么 对 谁」）
  │
  ├─ 【造消息 → 广播】
  │    ├─ LyraHealthSet.cpp:133       伤害消息  Verb = Lyra.Damage.Message
  │    ├─ LyraHealthComponent.cpp:171  淘汰消息  Verb = Lyra.Elimination.Message
  │    ├─ AssistProcessor.cpp:53       协助消息  Verb = Lyra.Assist.Message（监听淘汰后造）
  │    ├─ ElimChainProcessor.cpp:45    连杀链消息（监听淘汰后造）
  │    └─ ElimStreakProcessor.cpp:34   连击消息（监听淘汰后造）
  │         └─ 都走 UGameplayMessageSubsystem::BroadcastMessage(Message.Verb, Message)
  │
  ├─ 【收消息 → 监听】
  │    ├─ LyraDamageLogDebuggerComponent.cpp:84  OnDamageMessage
  │    ├─ AssistProcessor.cpp:23/40              OnDamageMessage / OnEliminationMessage
  │    ├─ ElimChainProcessor.cpp:22              OnEliminationMessage
  │    └─ ElimStreakProcessor.cpp:22             OnEliminationMessage
  │         └─ 都通过 MessageSubsystem.RegisterListener(频道标签, this, &ThisClass::OnXXX)
  │
  ├─ 【发到客户端：三条路】
  │    ├─ ALyraGameState::MulticastMessageToClients / MulticastReliableMessageToClients   （全客户端）
  │    ├─ ALyraPlayerState::ClientBroadcastMessage                                        （单个玩家）
  │    └─ FLyraVerbMessageReplication（FastArray 增量复制，PostReplicatedAdd/Change → RebroadcastMessage）
  │         └─ 客户端收到后统一：UGameplayMessageSubsystem::Get(...).BroadcastMessage(Message.Verb, Message)
  │
  └─ 【转换 / 工具】
       ├─ ULyraVerbMessageHelpers::VerbMessageToCueParameters      → 转成 FGameplayCueParameters 给 GAS Cue
       ├─ ULyraVerbMessageHelpers::CueParametersToVerbMessage      → 反向
       ├─ FLyraVerbMessage::ToString()（实现在 Helpers.cpp:16）     → 调试输出
       └─ FLyraVerbMessageReplicationEntry::GetDebugString()       → 转调 Message.ToString()
```

---

## 四、逐个使用点说清楚

### 1. `LyraHealthSet.cpp:133` —— 伤害消息

`AbilitySystem\Attributes\LyraHealthSet.cpp:128-145`：

```cpp
if (Data.EvaluatedData.Attribute == GetDamageAttribute())
{
	// Send a standardized verb message that other systems can observe
	if (Data.EvaluatedData.Magnitude > 0.0f)
	{
		FLyraVerbMessage Message;
		Message.Verb = TAG_Lyra_Damage_Message;
		Message.Instigator = Data.EffectSpec.GetEffectContext().GetEffectCauser();
		Message.InstigatorTags = *Data.EffectSpec.CapturedSourceTags.GetAggregatedTags();
		Message.Target = GetOwningActor();
		Message.TargetTags = *Data.EffectSpec.CapturedTargetTags.GetAggregatedTags();
		Message.Magnitude = Data.EvaluatedData.Magnitude;

		UGameplayMessageSubsystem& MessageSystem = UGameplayMessageSubsystem::Get(GetWorld());
		MessageSystem.BroadcastMessage(Message.Verb, Message);
	}
```

**逐行解释**：

| 行 | 解释 |
|---|---|
| `Data.EvaluatedData.Attribute == GetDamageAttribute()` | GE 执行到 `Damage` 属性时进来 |
| `FLyraVerbMessage Message;` | 在栈上造一条消息 |
| `Message.Verb = TAG_Lyra_Damage_Message;` | 频道 = `Lyra.Damage.Message` |
| `Message.Instigator = ...GetEffectCauser();` | 发起者取 EffectContext 里的 causer |
| `Message.Target = GetOwningActor();` | 承受者 = 拥有这个 AttributeSet 的 Actor |
| `InstigatorTags / TargetTags` | 从 GE Spec 抓到的双方聚合标签 |
| `Message.Magnitude = Data.EvaluatedData.Magnitude;` | 数值 = 本次伤害 |
| `BroadcastMessage(Message.Verb, Message);` | 以 `Verb` 为频道广播（同频道的人才能收到） |

### 2. `LyraHealthComponent.cpp:171` —— 淘汰消息

`Character\LyraHealthComponent.cpp:169-182`：

```cpp
// Send a standardized verb message that other systems can observe
{
	FLyraVerbMessage Message;
	Message.Verb = TAG_Lyra_Elimination_Message;
	Message.Instigator = DamageInstigator;
	Message.InstigatorTags = *DamageEffectSpec->CapturedSourceTags.GetAggregatedTags();
	Message.Target = ULyraVerbMessageHelpers::GetPlayerStateFromObject(AbilitySystemComponent->GetAvatarActor());
	Message.TargetTags = *DamageEffectSpec->CapturedTargetTags.GetAggregatedTags();

	UGameplayMessageSubsystem& MessageSystem = UGameplayMessageSubsystem::Get(GetWorld());
	MessageSystem.BroadcastMessage(Message.Verb, Message);
}
```

**逐行解释**：
- 频道 = `Lyra.Elimination.Message`
- `Target` 特意用 `ULyraVerbMessageHelpers::GetPlayerStateFromObject(...)` 把 Avatar 转成 **`PlayerState`**——因为监听者（Assist / ElimChain / ElimStreak）要在 `Payload.Target` 上直接 `Cast<APlayerState>`
- 这块在一个单独 `{}` 作用域里，`Message` 不会和外层局部冲突

### 3. `LyraGameState` —— 广播给所有客户端

`GameModes\LyraGameState.h:54-62`：

```cpp
// Send a message that all clients will (probably) get
// (use only for client notifications like eliminations, server join messages, etc... that can handle being lost)
UFUNCTION(NetMulticast, Unreliable, BlueprintCallable, Category = "Lyra|GameState")
void MulticastMessageToClients(const FLyraVerbMessage Message);

// Send a message that all clients will be guaranteed to get
// (use only for client notifications that cannot handle being lost)
UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category = "Lyra|GameState")
void MulticastReliableMessageToClients(const FLyraVerbMessage Message);
```

`GameModes\LyraGameState.cpp:103-114`：

```cpp
void ALyraGameState::MulticastMessageToClients_Implementation(const FLyraVerbMessage Message)
{
	if (GetNetMode() == NM_Client)
	{
		UGameplayMessageSubsystem::Get(this).BroadcastMessage(Message.Verb, Message);
	}
}

void ALyraGameState::MulticastReliableMessageToClients_Implementation(const FLyraVerbMessage Message)
{
	MulticastMessageToClients_Implementation(Message);
}
```

**逐行解释**：

| 行 | 解释 |
|---|---|
| `UFUNCTION(NetMulticast, Unreliable, BlueprintCallable)` | 服务端调，所有客户端收到；不可靠，丢了就丢了 |
| `UFUNCTION(NetMulticast, Reliable, ...)` | 同款但可靠 |
| `if (GetNetMode() == NM_Client)` | 只在客户端重新广播——服务端调用时不本地广播，避免重复 |
| `BroadcastMessage(Message.Verb, Message)` | 客户端本地消息子系统收到这个频道的人都能接到 |
| `MulticastReliable...` 转调不可靠版 | 可靠版实现只是转发，区别在 RPC 标记上 |

### 4. `LyraPlayerState` —— 广播给单个玩家

`Player\LyraPlayerState.h:124-127`：

```cpp
// Send a message to just this player
// (use only for client notifications like accolades, quest toasts, etc... that can handle being occasionally lost)
UFUNCTION(Client, Unreliable, BlueprintCallable, Category = "Lyra|PlayerState")
void ClientBroadcastMessage(const FLyraVerbMessage Message);
```

`Player\LyraPlayerState.cpp:292-299`：

```cpp
void ALyraPlayerState::ClientBroadcastMessage_Implementation(const FLyraVerbMessage Message)
{
	// This check is needed to prevent running the action when in standalone mode
	if (GetNetMode() == NM_Client)
	{
		UGameplayMessageSubsystem::Get(this).BroadcastMessage(Message.Verb, Message);
	}
}
```

**逐行解释**：
- `UFUNCTION(Client, Unreliable)` = 服务端调，只有这个 PlayerState 对应的客户端收到
- 同样用 `GetNetMode() == NM_Client` 挡掉单机模式下的本地执行（注释原话：`This check is needed to prevent running the action when in standalone mode`）

### 5. `FLyraVerbMessageReplication` —— FastArray 增量复制

`Messages\LyraVerbMessageReplication.h:19-38`：

```cpp
USTRUCT(BlueprintType)
struct FLyraVerbMessageReplicationEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()

	FLyraVerbMessageReplicationEntry()
	{}

	FLyraVerbMessageReplicationEntry(const FLyraVerbMessage& InMessage)
		: Message(InMessage)
	{
	}

	FString GetDebugString() const;

private:
	friend FLyraVerbMessageReplication;

	UPROPERTY()
	FLyraVerbMessage Message;
};
```

`Messages\LyraVerbMessageReplication.cpp:21-25, 36-59`：

```cpp
void FLyraVerbMessageReplication::AddMessage(const FLyraVerbMessage& Message)
{
	FLyraVerbMessageReplicationEntry& NewStack = CurrentMessages.Emplace_GetRef(Message);
	MarkItemDirty(NewStack);
}

void FLyraVerbMessageReplication::PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize)
{
	for (int32 Index : AddedIndices)
	{
		const FLyraVerbMessageReplicationEntry& Entry = CurrentMessages[Index];
		RebroadcastMessage(Entry.Message);
	}
}

void FLyraVerbMessageReplication::RebroadcastMessage(const FLyraVerbMessage& Message)
{
	check(Owner);
	UGameplayMessageSubsystem& MessageSystem = UGameplayMessageSubsystem::Get(Owner);
	MessageSystem.BroadcastMessage(Message.Verb, Message);
}
```

**逐行解释**：

| 行 | 解释 |
|---|---|
| `FLyraVerbMessageReplicationEntry` | FastArray 的一条记录，里面就是一个 `FLyraVerbMessage`（`UPROPERTY()` 才能被复制） |
| `AddMessage` | 服务端调：塞进数组 + `MarkItemDirty` 标记这一条要复制 |
| `PostReplicatedAdd` / `PostReplicatedChange` | 客户端收到增量后的回调 → `RebroadcastMessage` |
| `RebroadcastMessage` | `check(Owner)` 后 `UGameplayMessageSubsystem::Get(Owner)` 广播——**Owner 是拿 World 的入口** |

和 GameState/PlayerState 的区别：那两个是 RPC 直接传整个结构体；这个是 FastArray 走复制通道。

### 6. `ULyraVerbMessageHelpers` —— 和 GameplayCue 互转

`Messages\LyraVerbMessageHelpers.h:30-34`：

```cpp
UFUNCTION(BlueprintCallable, Category = "Lyra")
static FGameplayCueParameters VerbMessageToCueParameters(const FLyraVerbMessage& Message);

UFUNCTION(BlueprintCallable, Category = "Lyra")
static FLyraVerbMessage CueParametersToVerbMessage(const FGameplayCueParameters& Params);
```

`Messages\LyraVerbMessageHelpers.cpp:68-96`（节选）：

```cpp
FGameplayCueParameters ULyraVerbMessageHelpers::VerbMessageToCueParameters(const FLyraVerbMessage& Message)
{
	FGameplayCueParameters Result;

	Result.OriginalTag = Message.Verb;
	Result.Instigator = Cast<AActor>(Message.Instigator);
	Result.EffectCauser = Cast<AActor>(Message.Target);
	Result.AggregatedSourceTags = Message.InstigatorTags;
	Result.AggregatedTargetTags = Message.TargetTags;
	//@TODO: = Message.ContextTags;
	Result.RawMagnitude = Message.Magnitude;

	return Result;
}
```

**逐行解释**：

| 字段映射 | 说明 |
|---|---|
| `OriginalTag = Verb` | 频道标签当 Cue 的原始标签 |
| `Instigator = Cast<AActor>(Instigator)` | 消息里是 `UObject`，Cue 要 `AActor`，用 Cast（可能为空） |
| `EffectCauser = Cast<AActor>(Target)` | 承受者塞进 `EffectCauser` |
| `AggregatedSourceTags / AggregatedTargetTags` | 原样搬两边标签 |
| `RawMagnitude = Magnitude` | 数值 |
| `ContextTags` | 这版没搬（`//@TODO` 注释还在） |

反向 `CueParametersToVerbMessage`（`.cpp:83-96`）就是反过来逐字段填回去。

### 7. `ToString()` 为什么在 Helpers.cpp

`Messages\LyraVerbMessageHelpers.cpp:16-21`：

```cpp
FString FLyraVerbMessage::ToString() const
{
	FString HumanReadableMessage;
	FLyraVerbMessage::StaticStruct()->ExportText(/*out*/ HumanReadableMessage, this, /*Defaults=*/ nullptr, /*OwnerObject=*/ nullptr, PPF_None, /*ExportRootScope=*/ nullptr);
	return HumanReadableMessage;
}
```

**逐行解释**：
- `StaticStruct()` 拿 USTRUCT 反射结构
- `ExportText` 把本对象所有字段反射导出成文本（调试点/复制粘贴用的格式）
- 头文件里没有配对的 `LyraVerbMessage.cpp`，所以这个函数只能放在 `LyraVerbMessageHelpers.cpp`

---

## 五、监听方长什么样

### `LyraDamageLogDebuggerComponent`（游戏里自带的）

`Weapons\LyraDamageLogDebuggerComponent.cpp:84-98`：

```cpp
void ULyraDamageLogDebuggerComponent::OnDamageMessage(FGameplayTag Channel, const FLyraVerbMessage& Payload)
{
	if (Payload.Target == GetOwner())
	{
		FFrameDamageEntry& LogEntry = DamageLog.FindOrAdd(GFrameCounter);
		...
		LogEntry.NumImpacts++;
		LogEntry.SumDamage += -Payload.Magnitude;
	}
}
```

**逐行解释**：只关心「被打的是不是我」——`Payload.Target == GetOwner()`；然后按帧累加被打次数和伤害（`-Payload.Magnitude` 因为伤害是负值）。

### `AssistProcessor / ElimChainProcessor / ElimStreakProcessor`（ShooterCore 插件）

三个都继承 `UGameplayMessageProcessor`，`StartListening()` 里 `RegisterListener(频道标签, this, &ThisClass::OnXXX)`，回调形参都是 `(FGameplayTag Channel, const FLyraVerbMessage& Payload)`：

| 处理器 | 监听频道 | 干什么 |
|---|---|---|
| `AssistProcessor.cpp:23,40` | `Lyra.Damage.Message` + `Lyra.Elimination.Message` | 伤害时记 `DamageHistory[TargetPS][InstigatorPS] += Payload.Magnitude`；淘汰时给每个打过伤害但不是击杀者的人发 `Lyra.Assist.Message` |
| `ElimChainProcessor.cpp:22` | `Lyra.Elimination.Message` | `Payload.Instigator != Payload.Target` 时累计连杀链，命中 `ElimChainTags` 的表就发一条 `FLyraVerbMessage` |
| `ElimStreakProcessor.cpp:22` | `Lyra.Elimination.Message` | 累计 `PlayerStreakHistory` 击杀数，命中 `ElimStreakTags` 就发一条 `FLyraVerbMessage`；目标被杀时清掉目标的记录 |

### 还原工程 `Tenkaichi` 当前状态

| 位置 | 已复刻 | 未复刻 |
|---|---|---|
| `Source\LyraGame\Messages\` | `LyraVerbMessage.h:20` 定义、Helpers（`:15` include / `:25` `ToString` / `:99` / `:123`）、Replication（`:9` include / `:28` / `:73`，header `:9` include / `:52` 字段） | 无（Messages 目录整份已在） |
| 其它引用方 | `AbilitySystem\Attributes\LyraHealthSet.cpp:18` include / `:194` `FLyraVerbMessage Message;`；`GameModes\LyraGameState.cpp:15 / :152 / :163`、`LyraGameState.h:15 / :85 / :92` | `Character\LyraHealthComponent.cpp`、`Weapons\LyraDamageLogDebuggerComponent.cpp`、`Player\LyraPlayerState.cpp`、`Plugins\GameFeatures\ShooterCore\*` |

> 行号对照：还原工程因为每行上方加了中文注释，行号整体下移；上面列的是还原工程当前行号。

---

## 六、一句话记住

> `FLyraVerbMessage` = **全项目统一的「谁 对 谁 做了什么」消息格式**（Verb 频道 + 双方 + 标签 + 数值）。
> 造：`LyraHealthSet`（伤害）、`LyraHealthComponent`（淘汰）、ShooterCore 三个 MessageProcessor（协助 / 连杀链 / 连击）。
> 传：`GameState`（NetMulticast 全客户端）、`PlayerState`（Client 单玩家）、`FLyraVerbMessageReplication`（FastArray 增量）——客户端收到后统一走 `UGameplayMessageSubsystem::BroadcastMessage`。
> 收：`LyraDamageLogDebuggerComponent` 和三个 MessageProcessor；`ToString()` 实现在 `LyraVerbMessageHelpers.cpp`，还负责和 `FGameplayCueParameters` 互转。

---

## 依据清单

- 权威源 `Source\LyraGame\Messages\LyraVerbMessage.h:10-39` —— `FLyraVerbMessage` 结构体 + 7 字段 + `ToString()` 声明
- 权威源 `Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.cpp:10,133,144` —— 伤害消息
- 权威源 `Source\LyraGame\Character\LyraHealthComponent.cpp:14,171,181` —— 淘汰消息
- 权威源 `Source\LyraGame\GameModes\LyraGameState.h:10,57,62`、`.cpp:9,103,111` —— NetMulticast 两个函数
- 权威源 `Source\LyraGame\Player\LyraPlayerState.h:12,127`、`.cpp:19,292` —— Client 单播
- 权威源 `Source\LyraGame\Messages\LyraVerbMessageReplication.h:6,26,37,54,68`、`.cpp:6,21,54` —— FastArray 复制
- 权威源 `Source\LyraGame\Messages\LyraVerbMessageHelpers.h:10,31,34`、`.cpp:9,16,68,83` —— `ToString` + Cue 互转
- 权威源 `Source\LyraGame\Weapons\LyraDamageLogDebuggerComponent.cpp:7,84`、`.h:14,46` —— 监听伤害消息
- 权威源 `Plugins\GameFeatures\ShooterCore\Source\ShooterCoreRuntime\Private\MessageProcessors\{AssistProcessor,ElimChainProcessor,ElimStreakProcessor}.cpp`（`:6` include + 监听 / 造消息行）—— 插件里的监听方
- 还原工程 `Source\LyraGame\Messages\LyraVerbMessage.h:20`、`LyraVerbMessageHelpers.cpp:15,25,99,123`、`LyraVerbMessageReplication.h:9,52`、`LyraVerbMessageReplication.cpp:9,28,73`、`LyraHealthSet.cpp:18,194`、`LyraGameState.cpp:15,152,163`

**相关**：`LyraVerbMessageReplication哪里用到.md`（消息怎么跨网络传）、`LyraDamageLogDebuggerComponent.md`（监听方之一）、`LyraVerbMessageHelpers哪里用到.md`（转换工具）