# 08 — `GameModes\LyraGameState.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraGameState.h`（**98 行**）+ `.cpp`（**145 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraGameState.h` + `.cpp`
> **⚠️ S08 第 8 轮**。
> **⚠️ 全工程首次**：`AModularGameStateBase` 子类、`IAbilitySystemInterface`、`UFUNCTION(NetMulticast, ...)`、委托宏写在类体里、`extern ENGINE_API` 全局变量、`DOREPLIFETIME_CONDITION`、`_Implementation` 后缀。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**一局游戏的「全局公告板」** —— 挂 `ALyraGameState` 上：装 `ULyraExperienceManagerComponent`（S08 05 号，Experience 加载总指挥）+ 装一个全局 `ULyraAbilitySystemComponent`（播全局 Cue）+ 存服务器 FPS + 存回放录制者。

```text
ALyraGameState（AModularGameStateBase + IAbilitySystemInterface）
│
├─ ExperienceManagerComponent : ULyraExperienceManagerComponent（.h 79~80）
├─ AbilitySystemComponent     : ULyraAbilitySystemComponent（.h 83~84）
├─ ServerFPS                  : float（UPROPERTY(Replicated)）
├─ RecorderPlayerState        : APlayerState*（ReplicatedUsing = OnRep_...）
└─ OnRecorderPlayerStateChangedEvent : 多播委托（.h 74~75）
```

**它就是 05 号 ExperienceManagerComponent 的「主人」** —— 构造函数里 `CreateDefaultSubobject<ULyraExperienceManagerComponent>(...)`。

---

## 二、十二个要点

### ① `AModularGameStateBase` + `IAbilitySystemInterface`（`.h` 25）

```cpp
class LYRAGAME_API ALyraGameState : public AModularGameStateBase, public IAbilitySystemInterface
```

- 父类链：`AModularGameStateBase`（S01 插件）→ `AGameStateBase` → `AInfo` → `AActor`
- 接口 `IAbilitySystemInterface`（GAS）要求实现 `GetAbilitySystemComponent()`（`.h` 47）
- `UCLASS(Config = Game)`（`.h` 24，与 S07 03 / 05 同款）

### ② 委托宏写在**类体里**（`.h` 74~75）★ 全工程首次

```cpp
DECLARE_MULTICAST_DELEGATE_OneParam(FOnRecorderPlayerStateChanged, APlayerState*);
FOnRecorderPlayerStateChanged OnRecorderPlayerStateChangedEvent;
```

（S08 05 号是在文件作用域、类外声明的）

### ③ `UFUNCTION(NetMulticast, ...)`（`.h` 56 / 61）★ 全工程首次

| 说明符 | 含义 |
|---|---|
| `NetMulticast` | 服务器调 → 所有客户端执行 |
| `Unreliable` | 可能丢 |
| `Reliable` | 保证到 |

- 形参**按值传** `const FLyraVerbMessage Message`
- 实现要带 `_Implementation` 后缀（`.cpp` 103 / 111），**`.h` 里不声明**

### ④ `GetLyraAbilitySystemComponent()` 内联在头里（`.h` 51~52）

```cpp
UFUNCTION(BlueprintCallable, Category = "Lyra|GameState")
ULyraAbilitySystemComponent* GetLyraAbilitySystemComponent() const { return AbilitySystemComponent; }
```

- 第一次见到「函数体直接写在 `.h` 里的 UFUNCTION」
- 与 `.h` 47 行的 `GetAbilitySystemComponent()` 区别：52 返回具体类型且内联，47 返回基类且在 `.cpp` 实现

### ⑤ 构造函数里两种子对象创建写法（`.cpp` 28 / 32）★

```cpp
AbilitySystemComponent = ObjectInitializer.CreateDefaultSubobject<ULyraAbilitySystemComponent>(this, TEXT("AbilitySystemComponent"));
...
ExperienceManagerComponent = CreateDefaultSubobject<ULyraExperienceManagerComponent>(TEXT("ExperienceManagerComponent"));
```

第 28 行走 `ObjectInitializer`（显式传 `this`），第 32 行走 `this->CreateDefaultSubobject`（不传）—— **源项目原文，照抄别统一**。

### ⑥ `extern ENGINE_API float GAverageFPS;`（`.cpp` 19）★

- 第一次出现 `extern` 声明引擎全局变量
- 第 99 行 `ServerFPS = GAverageFPS;`

### ⑦ `DOREPLIFETIME_CONDITION`（`.cpp` 90）★

```cpp
DOREPLIFETIME(ThisClass, ServerFPS);
DOREPLIFETIME_CONDITION(ThisClass, RecorderPlayerState, COND_ReplayOnly);
```

- `COND_ReplayOnly`：只在回放时复制

### ⑧ `_Implementation` 后缀（`.cpp` 103 / 111）

```cpp
void ALyraGameState::MulticastMessageToClients_Implementation(const FLyraVerbMessage Message)
{
	if (GetNetMode() == NM_Client)
	{
		UGameplayMessageSubsystem::Get(this).BroadcastMessage(Message.Verb, Message);
	}
}
```

- 111 行直接转调上面那个

### ⑨ `SetRecorderPlayerState` 手动调复制回调（`.cpp` 121~133）

```cpp
if (RecorderPlayerState == nullptr)
{
	RecorderPlayerState = NewPlayerState;
	OnRep_RecorderPlayerState();
}
else
{
	UE_LOG(LogLyra, Warning, TEXT("SetRecorderPlayerState was called on %s but should only be called once per game on the primary user"), *GetName());
}
```

### ⑩ `SeamlessTravelTransitionCheckpoint` 倒序遍历删除（`.cpp` 72~83）

```cpp
for (int32 i = PlayerArray.Num() - 1; i >= 0; i--)
{
	APlayerState* PlayerState = PlayerArray[i];
	if (PlayerState && (PlayerState->IsABot() || PlayerState->IsInactive())) { RemovePlayerState(PlayerState); }
}
```

### ⑪ `.cpp` 16~17 行重复前置声明

```cpp
class APlayerState;      // .h 第 12 行已有
class FLifetimeProperty; // 新的
```

### ⑫ `.cpp` 21 行是纯空行（`.h` 里也没有 Tab 空行）

---

## 三、内部结构全景

```text
LyraGameState.h（98 行 / 含注释 138 行）
├─ #pragma once（3）
├─ #include "AbilitySystemInterface.h"（5）
├─ #include "ModularGameState.h"（6）
├─ #include "LyraGameState.generated.h"（8）
├─ struct FLyraVerbMessage;（10）
├─ 6 个前置声明（12~17）★ UObject / FFrame 用不到
├─ /** 块注释 */（19~23）★ 已译中文
├─ UCLASS(Config = Game)（24）
├─ class LYRAGAME_API ALyraGameState : public AModularGameStateBase, public IAbilitySystemInterface（25~98）
│  ├─ GENERATED_BODY()（27）
│  ├─ public:（29）构造函数（31）
│  │  ├─ AActor 接口 4 个 override（34~37）
│  │  ├─ AGameStateBase 接口 3 个 override（41~43）
│  │  ├─ IAbilitySystemInterface 1 个 override（47）
│  │  ├─ GetLyraAbilitySystemComponent 内联（51~52）
│  │  ├─ 两个 NetMulticast（56~57 / 61~62）
│  │  ├─ GetServerFPS / SetRecorderPlayerState / GetRecorderPlayerState（65~71）
│  │  └─ 委托宏 + 成员（74~75）
│  ├─ private:（77）ExperienceManagerComponent（79~80）+ AbilitySystemComponent（83~84）
│  └─ protected:（86）ServerFPS（87~88）+ RecorderPlayerState（92~93）+ OnRep（95~96）
└─ };

LyraGameState.cpp（145 行 / 含注释 209 行）
├─ 10 个 include（3~12）
├─ UE_INLINE_GENERATED_CPP_BY_NAME（14）
├─ 2 个前置声明（16~17）★ APlayerState 重复
├─ extern ENGINE_API float GAverageFPS（19）
├─ 构造函数（22~35）
├─ PreInitializeComponents（37~40）
├─ PostInitializeComponents（42~48）
├─ GetAbilitySystemComponent（50~53）
├─ EndPlay（55~58）
├─ AddPlayerState（60~63）
├─ RemovePlayerState（65~70）
├─ SeamlessTravelTransitionCheckpoint（72~83）
├─ GetLifetimeReplicatedProps（85~91）
├─ Tick（93~101）
├─ MulticastMessageToClients_Implementation（103~109）
├─ MulticastReliableMessageToClients_Implementation（111~114）
├─ GetServerFPS（116~119）
├─ SetRecorderPlayerState（121~133）
├─ GetRecorderPlayerState（135~140）
└─ OnRep_RecorderPlayerState（142~145）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `AbilitySystemInterface.h` | `IAbilitySystemInterface` | 引擎（GAS） | ✅ |
| `ModularGameState.h` | `AModularGameStateBase` | **S01 插件** | ✅ |
| `AbilitySystem/LyraAbilitySystemComponent.h` | `ULyraAbilitySystemComponent` | **S10 才建** | ⚠️ **悬空** |
| `GameModes/LyraExperienceManagerComponent.h` | S08 第 5 轮 | 已建 | ✅ |
| `Messages/LyraVerbMessage.h` | `FLyraVerbMessage` | **S06 已建** | ✅ |
| `Player/LyraPlayerState.h` | `ALyraPlayerState` | **S12 才建** | ⚠️ **悬空** |
| `GameFramework/GameplayMessageSubsystem.h` | `UGameplayMessageSubsystem` | S01 插件 | ✅ |
| `LyraLogChannels.h` | `LogLyra` | S00 | ✅ |
| `Net/UnrealNetwork.h` | `DOREPLIFETIME` | 引擎 | ✅ |
| `Async/TaskGraphInterfaces.h` | 任务图 | 引擎 | ✅ |

> ⚠️ **两处悬空**（`.cpp` 第 5 / 10 行都是无条件 include）：
> - `LyraAbilitySystemComponent.h` → **S10** 才建
> - `LyraPlayerState.h` → **S12** 才建
> 所以本轮 `.cpp` 现在编不过 —— 属路线刻意偏差。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 25 行多继承：`AModularGameStateBase` + `IAbilitySystemInterface`。
3. ⚠️ `.h` 52 行 **内联函数写在头里**。
4. ⚠️ `.h` 56 / 61 行 **`UFUNCTION(NetMulticast, ...)`**；实现带 `_Implementation` 后缀。
5. ⚠️ `.h` 74~75 行 **委托宏写在类体里**（带分号）。
6. ⚠️ `.h` 92 行 `ReplicatedUsing = OnRep_RecorderPlayerState` —— `=` 两边**有空格**（对比 05 号无空格）。
7. ⚠️ `.cpp` 28 / 32 行 **两种 `CreateDefaultSubobject` 写法并存**（照抄）。
8. ⚠️ `.cpp` 16~17 行重复前置声明（`APlayerState`）。
9. ⚠️ `.cpp` 19 行 `extern ENGINE_API float GAverageFPS;`。
10. 敲完说「下一步」→ 剔注释逐字比对 → 发第 9 轮 `LyraGameMode.h` + `.cpp`（85 + 522 行，S08 最后一重）。

---

## 六、本文件在项目里的位置

```text
现在：全局公告板 + ExperienceManagerComponent 的主人
往后：
├─ 09 LyraGameMode（开局时调 SetCurrentExperience）
├─ 10 LyraBotCreationComponent（用 GameState 上的组件）
└─ S10 ULyraAbilitySystemComponent / S12 ALyraPlayerState（本轮 `.cpp` 悬空依赖）
```

---

**下一步**：第 9 轮 `Source\LyraGame\GameModes\LyraGameMode.h` + `.cpp`（85 + 522 行）。