# 10 — `GameModes\LyraBotCreationComponent.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraBotCreationComponent.h`（**63 行**）+ `.cpp`（**182 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraBotCreationComponent.h` + `.cpp`
> **⚠️ S08 第 10 轮 —— S08 收官**。
> **⚠️ 全工程首次**：`UCLASS(Blueprintable, Abstract)`、`BlueprintNativeEvent`、`BlueprintAuthorityOnly`、`WITH_SERVER_CODE` / `#else // !WITH_SERVER_CODE` 双实现、`GetGameStateChecked` / `GetGameMode<T>`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**服务器上的「机器人招募处」** —— 挂在 GameState 上，等 Experience 加载完，在服务器端按配置数量生成一批 AI 机器人（带随机名字），还能删。

```text
ULyraBotCreationComponent（UGameStateComponent，抽象类）

BeginPlay()
  └─ 在 GameState 上找 ExperienceManagerComponent
     └─ CallOrRegister_OnExperienceLoaded_LowPriority(OnExperienceLoaded)  ← ★ 低优先级

OnExperienceLoaded()
  └─ #if WITH_SERVER_CODE → HasAuthority() → ServerCreateBots()

ServerCreateBots_Implementation()
  ├─ 没配 BotControllerClass → return
  ├─ RemainingBotNames = RandomBotNames（重置名字池）
  ├─ EffectiveBotCount = NumBotsToCreate
  ├─ GIsEditor → 开发者设置 bOverrideBotCount / OverrideNumPlayerBotsToSpawn 覆盖
  ├─ OptionsString 的 NumBots 覆盖
  └─ 循环 SpawnOneBot()

SpawnOneBot()
  ├─ SpawnActor<AAIController>(BotControllerClass, ZeroVector, ZeroRotator, SpawnInfo)
  ├─ SetPlayerName(CreateBotName(PlayerState->GetPlayerId()))
  ├─ GameMode->GenericPlayerInitialization(NewController)
  ├─ GameMode->RestartPlayer(NewController)
  ├─ PawnExtComponent->CheckDefaultInitialization()
  └─ SpawnedBotList.Add(NewController)

RemoveOneBot()
  ├─ 随机挑一个 → RemoveAtSwap
  ├─ 有血量组件 → DamageSelfDestruct()；否则 → Pawn->Destroy()
  └─ Controller->Destroy()
```

---

## 二、十五个要点

### ① `UCLASS(Blueprintable, Abstract)`（`.h` 13）★ 全工程首次

- `Blueprintable`：允许派生蓝图子类（与 S08 02 号的 `NotBlueprintable` 相反）
- `Abstract`：抽象类，不能直接在编辑器里 new / 放场景
- 没有 `LYRAGAME_API`

### ② `BlueprintNativeEvent`（`.h` 53）★ 全工程首次

```cpp
UFUNCTION(BlueprintNativeEvent, BlueprintAuthorityOnly, Category=Gameplay)
void ServerCreateBots();
```

| 说明符 | 含义 |
|---|---|
| `BlueprintCallable` | 蓝图可调（C++ 实现） |
| **`BlueprintNativeEvent`** | **蓝图可覆写**，C++ 给默认实现 |
| `BlueprintImplementableEvent` | 蓝图必须实现，C++ 不实现 |

- `.cpp` 第 44 行实现带 `_Implementation` 后缀；`.h` 声明不带

### ③ `BlueprintAuthorityOnly`（`.h` 45 / 49 / 53）★ 全工程首次

- 三个 UFUNCTION 都带（`SpawnOneBot` / `RemoveOneBot` / `ServerCreateBots`）
- 含义：只能在服务器权威端在蓝图里调

### ④ `#if WITH_SERVER_CODE` / `#else // !WITH_SERVER_CODE` 双实现（`.h` 56~62、`.cpp` 34~182）★

- 服务器构建：正常实现
- 纯客户端构建：三个函数都变成 `ensureMsgf(0, TEXT("Bot functions do not exist in LyraClient!"));`
- `.h` 第 57 行 `public:` **第三次出现**
- `.h` 第 58~59 行 `Cheat_AddBot` / `Cheat_RemoveBot` 内联在头里（只在服务器代码里存在）

### ⑤ `GetGameStateChecked<AGameStateBase>()`（`.cpp` 26）★

- `UGameStateComponent` 提供：取所属游戏状态（取不到断言）
- 对应 `GetGameMode<T>()`（`.cpp` 68 / 108）

### ⑥ `GetGameMode<T>()`（`.cpp` 68 / 108）

```cpp
if (AGameModeBase* GameModeBase = GetGameMode<AGameModeBase>())
...
ALyraGameMode* GameMode = GetGameMode<ALyraGameMode>();
```

### ⑦ `FMath::RandRange` / `RemoveAtSwap` / `FString::Printf`（`.cpp` 85 / 87 / 137 / 140 / 92 / 93）

```cpp
const int32 NameIndex = FMath::RandRange(0, RemainingBotNames.Num() - 1);
RemainingBotNames.RemoveAtSwap(NameIndex);
PlayerIndex = FMath::RandRange(260, 260+100);
Result = FString::Printf(TEXT("Tinplate %d"), PlayerIndex);
```

- ★ `"Tinplate %d"` 英文保留（源项目原文）
- `RemoveAtSwap`：把末尾元素挪到 i 再弹出（O(1)）

### ⑧ `FActorSpawnParameters` + `ESpawnActorCollisionHandlingMethod`（`.cpp` 100~104）

```cpp
SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
SpawnInfo.OverrideLevel = GetComponentLevel();
SpawnInfo.ObjectFlags |= RF_Transient;
```

### ⑨ `ULyraHealthComponent::FindHealthComponent` + `DamageSelfDestruct()`（`.cpp` 147 / 151）

```cpp
if (ULyraHealthComponent* HealthComponent = ULyraHealthComponent::FindHealthComponent(ControlledPawn))
{
	HealthComponent->DamageSelfDestruct();
}
else
{
	ControlledPawn->Destroy();
}
```

### ⑩ `ESpawnActorCollisionHandlingMethod::AlwaysSpawn`（`.cpp` 101）

### ⑪ `UGameplayStatics::GetIntOption`（`.cpp` 70）★

```cpp
EffectiveBotCount = UGameplayStatics::GetIntOption(GameModeBase->OptionsString, TEXT("NumBots"), EffectiveBotCount);
```

### ⑫ `DeveloperSettings` 覆盖（`.cpp` 57~65）

```cpp
if (GIsEditor)
{
	const ULyraDeveloperSettings* DeveloperSettings = GetDefault<ULyraDeveloperSettings>();
	if (DeveloperSettings->bOverrideBotCount)
	{
		EffectiveBotCount = DeveloperSettings->OverrideNumPlayerBotsToSpawn;
	}
}
```

### ⑬ `.cpp` 第 60 行是**两个 Tab 的空白行**（`'\t\t'`）

### ⑭ `OnExperienceLoaded` 里小范围 `#if WITH_SERVER_CODE`（`.cpp` 32~40）

```cpp
void ULyraBotCreationComponent::OnExperienceLoaded(const ULyraExperienceDefinition* Experience)
{
#if WITH_SERVER_CODE
	if (HasAuthority())
	{
		ServerCreateBots();
	}
#endif
}
```

### ⑮ `Cheat_AddBot` / `Cheat_RemoveBot` 内联在头里（`.h` 58~59）

```cpp
void Cheat_AddBot() { SpawnOneBot(); }
void Cheat_RemoveBot() { RemoveOneBot(); }
```

---

## 三、内部结构全景

```text
LyraBotCreationComponent.h（63 行 / 含注释 101 行）
├─ #pragma once（3）
├─ #include "Components/GameStateComponent.h"（5）
├─ #include "LyraBotCreationComponent.generated.h"（7）
├─ 3 个前置声明（9~11）
├─ UCLASS(Blueprintable, Abstract)（13）★
├─ class ULyraBotCreationComponent : public UGameStateComponent（14~63）
│  ├─ GENERATED_BODY()（16）
│  ├─ public:（18）构造函数（19）+ BeginPlay override（22）
│  ├─ private:（25）OnExperienceLoaded（26）
│  ├─ protected:（28）三个字段（29~36）+ RemainingBotNames（38）
│  ├─ protected:（40）SpawnedBotList（41~42）
│  │  ├─ SpawnOneBot（45~46）
│  │  ├─ RemoveOneBot（49~50）
│  │  └─ ServerCreateBots（53~54）
│  └─ #if WITH_SERVER_CODE public:（56~62）两个 Cheat + CreateBotName
└─ };

LyraBotCreationComponent.cpp（182 行 / 含注释 279 行）
├─ 10 个 include（3~12）
├─ UE_INLINE_GENERATED_CPP_BY_NAME（14）
├─ 构造函数（16~19）
├─ BeginPlay（21~30）
├─ OnExperienceLoaded（32~40）
├─ #if WITH_SERVER_CODE（42）
│  ├─ ServerCreateBots_Implementation（44~78）
│  ├─ CreateBotName（80~96）
│  ├─ SpawnOneBot（98~129）
│  └─ RemoveOneBot（131~163）
├─ #else // !WITH_SERVER_CODE（165）
│  ├─ ServerCreateBots_Implementation（167~170）
│  ├─ SpawnOneBot（172~175）
│  └─ RemoveOneBot（177~180）
└─ #endif（182）
```

---

## 四、依赖分析

| `.cpp` 行 | include | 状态 |
|---|---|---|
| 4 `LyraGameMode.h` | S08 09 | ✅ |
| 5 `Engine/World.h` / 6 `GameFramework/PlayerState.h` | 引擎 | ✅ |
| 7 `GameModes/LyraExperienceManagerComponent.h` | S08 05 | ✅ |
| **8** `Development/LyraDeveloperSettings.h` | `ULyraDeveloperSettings` | ❌ 工程里还没有 |
| **9** `Character/LyraPawnExtensionComponent.h` | S11 | ⚠️ |
| 10 `AIController.h` | 引擎 | ✅ |
| 11 `Kismet/GameplayStatics.h` | 引擎 | ✅ |
| **12** `Character/LyraHealthComponent.h` | S10 | ⚠️ |

> ⚠️ 3 个悬空 include → 本轮 `.cpp` 现在编不过。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 13 行 `UCLASS(Blueprintable, Abstract)` —— 首次 `Abstract`。
3. ⚠️ `.h` 53 行 `BlueprintNativeEvent` —— 实现带 `_Implementation` 后缀。
4. ⚠️ `.h` 45 / 49 / 53 行 `BlueprintAuthorityOnly`。
5. ⚠️ `.h` 38 行 `RemainingBotNames` **没有 UPROPERTY**。
6. ⚠️ `.h` 40 行第二个 `protected:`；57 行 `public:` 第三次出现。
7. ⚠️ `.cpp` 第 60 行是**两个 Tab 的空白行**。
8. ⚠️ `.cpp` 93 行 `"Tinplate %d"` 英文保留。
9. 敲完说「下一步」→ 验收 → **S08 收官**；下一阶段 S09 Teams（22 个文件 / ? 轮）。

---

## 六、本文件在项目里的位置

```text
现在：服务器上的「机器人招募处」（挂在 GameState 上，等 Experience 加载完才创建）
往后：
├─ 依赖的 S10 / S11 类：ULyraHealthComponent / ULyraPawnExtensionComponent
└─ S08 完结后进入 S09 Teams（队伍系统）
```

---

**下一步**：验收通过后进入 **S09 Teams**（阶段总 md 待建）。