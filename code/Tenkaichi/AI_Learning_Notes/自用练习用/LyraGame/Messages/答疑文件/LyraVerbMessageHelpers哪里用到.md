# `LyraVerbMessageHelpers.h` 哪里用到

> 这个文件是一个**消息工具函数库**——继承引擎的 `UBlueprintFunctionLibrary`，带 `LYRAGAME_API` 导出（所以别的模块也能调），4 个 `static` 函数全部暴露给蓝图。
> 一句话：**C++ 里只被 2 个外部文件 include，且都只调了同一个函数 `GetPlayerStateFromObject`**——`Character\LyraHealthComponent.cpp:175` 和 ShooterCore 插件的 `AssistProcessor.cpp:27,29`；其余 3 个函数（`GetPlayerControllerFromObject` / `VerbMessageToCueParameters` / `CueParametersToVerbMessage`）在 C++ 里零调用。

---

## 一、这个文件是什么（快速过）

`Messages\LyraVerbMessageHelpers.h:18-35`：

```cpp
UCLASS()
class LYRAGAME_API ULyraVerbMessageHelpers : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Lyra")
	static APlayerState* GetPlayerStateFromObject(UObject* Object);

	UFUNCTION(BlueprintCallable, Category = "Lyra")
	static APlayerController* GetPlayerControllerFromObject(UObject* Object);

	UFUNCTION(BlueprintCallable, Category = "Lyra")
	static FGameplayCueParameters VerbMessageToCueParameters(const FLyraVerbMessage& Message);

	UFUNCTION(BlueprintCallable, Category = "Lyra")
	static FLyraVerbMessage CueParametersToVerbMessage(const FGameplayCueParameters& Params);
};
```

**逐行解释**：

| 函数 | 干嘛的 | 实现位置 |
|---|---|---|
| `GetPlayerStateFromObject` | 传 `PlayerController` → 取它的 `PlayerState`；传 `PlayerState` → 返回它；传 `Pawn` → 取 `GetPlayerState()`；其余返回 `nullptr` | `.cpp:26-46` |
| `GetPlayerControllerFromObject` | 传 `PlayerController` → 返回它；传 `PlayerState` → 取 `GetPlayerController()`；传 `Pawn` → 取 `Cast<APlayerController>(GetController())`；其余返回 `nullptr` | `.cpp:48-66` |
| `VerbMessageToCueParameters` | `FLyraVerbMessage` → `FGameplayCueParameters`（让 Cue 能用消息的标签/数值播特效） | `.cpp:68-81` |
| `CueParametersToVerbMessage` | 反向转换 | `.cpp:83-96` |

`LYRAGAME_API` 在类名前——因为 `Plugins` 里的 `ShooterCoreRuntime` 模块要 `#include` 它并调函数，不带导出宏就链接不到。

---

## 二、哪里用到（C++ 层）

在 `Source\LyraGame`、`Source\LyraEditor`、`Plugins\*` 的 `.h/.cpp/.cs` 里找 `LyraVerbMessageHelpers` 及四个函数名，全部命中只有：

| 文件 | 位置 | 内容 |
|---|---|---|
| `Messages\LyraVerbMessageHelpers.h` | `:7` / `:19` / `:25,28,31,34` | generated.h / 类 / 四个函数声明 |
| `Messages\LyraVerbMessageHelpers.cpp` | `:3` | `#include "LyraVerbMessageHelpers.h"` |
| `Messages\LyraVerbMessageHelpers.cpp` | `:26,48,68,83` | 四个函数的实现（外加 `:16` 的 `FLyraVerbMessage::ToString()`） |
| `Character\LyraHealthComponent.cpp` | `:15` | `#include "Messages/LyraVerbMessageHelpers.h"` |
| `Character\LyraHealthComponent.cpp` | `:175` | `ULyraVerbMessageHelpers::GetPlayerStateFromObject(...)` |
| `Plugins\...\ShooterCoreRuntime\Private\MessageProcessors\AssistProcessor.cpp` | `:7` | `#include "Messages/LyraVerbMessageHelpers.h"` |
| `Plugins\...\ShooterCoreRuntime\Private\MessageProcessors\AssistProcessor.cpp` | `:27,29` | `ULyraVerbMessageHelpers::GetPlayerStateFromObject(...)` ×2 |

**别处 0 命中**：`Source\LyraEditor`、其余 `LyraGame` 文件里没有出现它。

### 调用点 1：`LyraHealthComponent.cpp:175` —— 淘汰消息的 Target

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

| 行 | 解释 |
|---|---|
| `Message.Verb = TAG_Lyra_Elimination_Message;` | 频道 = `Lyra.Elimination.Message` |
| `Message.Target = ULyraVerbMessageHelpers::GetPlayerStateFromObject(AbilitySystemComponent->GetAvatarActor());` | 把「死掉的 Avatar」转成 **PlayerState** 当 Target —— 因为监听淘汰消息的 `AssistProcessor` / `ElimChainProcessor` / `ElimStreakProcessor` 会直接 `Cast<APlayerState>(Payload.Target)` |
| 传进来的 `AvatarActor` 是 `APawn` | `GetPlayerStateFromObject` 走 `Cast<APawn>` 分支 → `TargetPawn->GetPlayerState()` |
| 之后 | `MessageSystem.BroadcastMessage(Message.Verb, Message)` 广播 |

### 调用点 2：`AssistProcessor.cpp:27,29` —— 伤害来源 / 承受者转 PlayerState

`Plugins\...\ShooterCoreRuntime\Private\MessageProcessors\AssistProcessor.cpp:23-37`：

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
| `Payload.Instigator != Payload.Target` | 自己打自己不算协助 |
| `:27` | `Payload.Instigator` 可能是 `PlayerState` / `PlayerController` / `Pawn`（伤害消息里是 EffectCauser，类型不定），统一过一遍 `GetPlayerStateFromObject` 变成 `APlayerState*` |
| `:29` | `Payload.Target` 同样处理 |
| 之后 | 拿两个 PlayerState 当 key 往 `DamageHistory` 里累加伤害 |

---

## 三、完整使用版图

```
ULyraVerbMessageHelpers
  │
  ├─ GetPlayerStateFromObject        ← 2 个 C++ 调用点
  │    ├─ LyraHealthComponent.cpp:175   淘汰消息：把被杀的 Avatar 转成 PlayerState 当 Target
  │    └─ AssistProcessor.cpp:27,29     伤害消息：把 Instigator / Target 都转成 PlayerState 记账
  │
  ├─ GetPlayerControllerFromObject   ← C++ 零调用
  ├─ VerbMessageToCueParameters      ← C++ 零调用
  └─ CueParametersToVerbMessage      ← C++ 零调用
```

### 四个函数逐个看：C++ 里谁调了

| 函数 | 源项目 `.h` 声明 | 源项目 `.cpp` 实现 | C++ 调用者 |
|---|---|---|---|
| `GetPlayerStateFromObject` | `.h:24-25` | `.cpp:26-46` | **`LyraHealthComponent.cpp:175`**、**`AssistProcessor.cpp:27,29`** |
| `GetPlayerControllerFromObject` | `.h:27-28` | `.cpp:48-66` | 无 |
| `VerbMessageToCueParameters` | `.h:30-31` | `.cpp:68-81` | 无 |
| `CueParametersToVerbMessage` | `.h:33-34` | `.cpp:83-96` | 无 |

**注**：`LyraVerbMessageHelpers.cpp:16` 还有 `FLyraVerbMessage::ToString()` 的实现——但那是 `FLyraVerbMessage` 的成员函数，不算本类函数，调用方是 `FLyraVerbMessageReplicationEntry::GetDebugString()`（`LyraVerbMessageReplication.cpp:13-16`）。

---

## 四、其余三个函数为什么 C++ 里没人调

和 `LyraActorUtilities.h` / `LyraSystemStatics.h` 一样：**`UBlueprintFunctionLibrary` 子类 + 全 `static` + `UFUNCTION(BlueprintCallable)`**。

| 函数 | 用途（给谁） |
|---|---|
| `GetPlayerControllerFromObject` | 从 PlayerState / Pawn 反查 PlayerController（蓝图节点） |
| `VerbMessageToCueParameters` | 消息 → Cue 参数，让 Cue 能播特效 |
| `CueParametersToVerbMessage` | Cue 参数 → 消息 |

`BlueprintCallable` 只说明「节点在蓝图里能搜到」，**证明不了**蓝图里真的画了它；蓝图层有没有人用，光看 `.h/.cpp` 代码证明不了。

---

## 五、顺带看到的细节

### 还原工程与源项目的一处差异

- **头文件**：还原工程 `Source\LyraGame\Messages\LyraVerbMessageHelpers.h:31` 与源项目 `:19` 同款（`class LYRAGAME_API ULyraVerbMessageHelpers : public UBlueprintFunctionLibrary`）
- **`.cpp` 里**：还原工程多了一个 `FLyraVerbMessage::ToString()` 的实现（`:25-33`），带注释说明「09 号 LyraVerbMessage.h 第 60 行声明的 ToString() 的实现」
- **引用方**：还原工程目前只有 `Messages\` 目录整份（`LyraVerbMessageHelpers.cpp:4` 自己 include）；`Character\LyraHealthComponent.cpp`、`Plugins\GameFeatures\ShooterCore\*` 还没复刻进来

### 四个函数的实现要点（`.cpp`）

`Messages\LyraVerbMessageHelpers.cpp:26-66`：

```cpp
APlayerState* ULyraVerbMessageHelpers::GetPlayerStateFromObject(UObject* Object)
{
	if (APlayerController* PC = Cast<APlayerController>(Object))
	{
		return PC->PlayerState;
	}

	if (APlayerState* TargetPS = Cast<APlayerState>(Object))
	{
		return TargetPS;
	}

	if (APawn* TargetPawn = Cast<APawn>(Object))
	{
		if (APlayerState* TargetPS = TargetPawn->GetPlayerState())
		{
			return TargetPS;
		}
	}
	return nullptr;
}
```

**逐行解释**：

| 分支 | 传入 | 返回 |
|---|---|---|
| ① | `APlayerController` | 直接取 `PC->PlayerState` |
| ② | `APlayerState` | 原样返回 |
| ③ | `APawn` | `TargetPawn->GetPlayerState()`（可能为空，空就掉到 `return nullptr`） |
| ④ | 其它 | `nullptr` |

`GetPlayerControllerFromObject`（`.cpp:48-66`）是镜像写法：`PC` 直接返回、`APlayerState` 取 `GetPlayerController()`、`APawn` 取 `Cast<APlayerController>(TargetPawn->GetController())`，其余 `nullptr`。

`VerbMessageToCueParameters` / `CueParametersToVerbMessage`（`.cpp:68-96`）是字段一一对应搬：`Verb ↔ OriginalTag`、`Instigator ↔ Instigator`（`Cast<AActor>`）、`Target ↔ EffectCauser`（`Cast<AActor>`）、`InstigatorTags/TargetTags ↔ AggregatedSourceTags/AggregatedTargetTags`、`Magnitude ↔ RawMagnitude`；`ContextTags` 两边都是 `//@TODO` 没搬。

---

## 六、一句话记住

> `LyraVerbMessageHelpers.h` 在 C++ 里只有 2 个外部 include：`Character\LyraHealthComponent.cpp:15`（`:175` 调 `GetPlayerStateFromObject`）和 ShooterCore 插件的 `AssistProcessor.cpp:7`（`:27,29` 调 `GetPlayerStateFromObject`）。
> 其余三个函数（`GetPlayerControllerFromObject` / `VerbMessageToCueParameters` / `CueParametersToVerbMessage`）在 C++ 里零调用——都是蓝图函数库的静态函数。

---

## 依据清单

- 权威源 `Source\LyraGame\Messages\LyraVerbMessageHelpers.h:18-35` —— 类 + 四个函数声明（`:19` 带 `LYRAGAME_API`）
- 权威源 `Source\LyraGame\Messages\LyraVerbMessageHelpers.cpp:3,26,48,68,83` —— include + 四个实现（另 `:16` 实现 `FLyraVerbMessage::ToString()`）
- 权威源 `Source\LyraGame\Character\LyraHealthComponent.cpp:15,175` —— 调用点 1
- 权威源 `Plugins\GameFeatures\ShooterCore\Source\ShooterCoreRuntime\Private\MessageProcessors\AssistProcessor.cpp:7,27,29` —— 调用点 2
- 引擎 5.6 `Runtime\Engine\Classes\Kismet\BlueprintFunctionLibrary.h:12-15` —— 函数库基类说明
- 还原工程 `Source\LyraGame\Messages\LyraVerbMessageHelpers.h:31,40,45,49,53`、`.cpp:4,25,99,123`

**相关**：`LyraVerbMessage哪里用到.md`（消息结构本身的使用点）、`LyraActorUtilities哪里用到.md`、`LyraSystemStatics哪里用到.md`（同款蓝图函数库）