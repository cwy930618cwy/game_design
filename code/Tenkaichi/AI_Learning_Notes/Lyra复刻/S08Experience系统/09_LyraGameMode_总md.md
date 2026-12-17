# 09 — `GameModes\LyraGameMode.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraGameMode.h`（**85 行**）+ `.cpp`（**522 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraGameMode.h` + `.cpp`
> **⚠️ S08 第 9 轮 —— S08 代码量最大的一轮**（`.h` 85 + `.cpp` 522 = **607 行**）。
> **⚠️ 全工程首次**：`AModularGameModeBase` 子类、`UCLASS(Meta = (ShortTooltip=...))`、前置声明枚举带 `: uint8`、`AddDynamic` / `RemoveDynamic`、`RF_Transient` + `bDeferConstruction`、`FConstPlayerControllerIterator`、`FParse::Value`。
> ⚠️ 本轮 `.cpp` 有 **7 个悬空 include**（S11 / S12 / S18 才建）→ 现在编不过，属路线刻意偏差。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**一局游戏的「开局流程总导演」** —— 决定用哪个 Experience、等它加载完、把玩家 Pawn 生成出来、管理出生点与重启。

```text
ALyraGameMode（AModularGameModeBase）

开局：
├─ 构造函数：7 个类属性全换成 Lyra 版本（GameState / GameSession / PC / PS / Pawn / HUD ...）
├─ InitGame() → 下一帧 SetTimerForNextTick(HandleMatchAssignmentIfNotExpectingOne)
├─ HandleMatchAssignmentIfNotExpectingOne()  ← 优先级链决定用哪个 Experience
│     1. OptionsString（URL 参数）
│     2. DeveloperSettings（仅 PIE）
│     3. 命令行 -Experience=
│     4. WorldSettings 的 DefaultGameplayExperience
│     5. 专用服务器登录
│     6. 兜底 B_LyraDefaultExperience
│   └─ OnMatchAssignmentGiven(id, source) → ExperienceComponent->SetCurrentExperience(id)
├─ InitGameState() → CallOrRegister_OnExperienceLoaded(OnExperienceLoaded)
├─ OnExperienceLoaded() → 给已登录的玩家 RestartPlayer
└─ 之后：GetDefaultPawnClassForController → SpawnDefaultPawnAtTransform → ChoosePlayerStart ...
```

---

## 二、十五个要点

### ① `UCLASS(Config = Game, Meta = (ShortTooltip = "..."))`（`.h` 34）★

- 第一次出现 `Meta = (ShortTooltip = ...)`（类选择框短提示）
- ★ 写的是 **`Meta`（大 M）**；`Config = Game` 同 S07 03 / 05、S08 08

### ② `enum class ECommonSessionOnlineMode : uint8;`（`.h` 20）★

```cpp
enum class ECommonSessionOnlineMode : uint8;
```

- 第一次见到「前置声明枚举」—— **必须带底层类型 `: uint8`**
- 完整定义在 CommonSession 插件（`.cpp` 27 行 include）

### ③ `DECLARE_MULTICAST_DELEGATE_TwoParams`（`.h` 27）★

```cpp
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnLyraGameModePlayerInitialized, AGameModeBase* /*GameMode*/, AController* /*NewPlayer*/);
```

- 参数名注释 `/*GameMode*/` `/*NewPlayer*/` 保留
- 成员在 `.h` 70 行；广播在 `.cpp` 466 行

### ④ 构造函数给 **7 个类属性**赋值（`.cpp` 33~43）★

```cpp
GameStateClass = ALyraGameState::StaticClass();
GameSessionClass = ALyraGameSession::StaticClass();
PlayerControllerClass = ALyraPlayerController::StaticClass();
ReplaySpectatorPlayerControllerClass = ALyraReplayPlayerController::StaticClass();
PlayerStateClass = ALyraPlayerState::StaticClass();
DefaultPawnClass = ALyraCharacter::StaticClass();
HUDClass = ALyraHUD::StaticClass();
```

其中只有前两个（`ALyraGameState`、`ALyraGameSession`）已建；其它 S11 / S12 / S18 才建。

### ⑤ `FPrimaryAssetId` 的三种构造（`.cpp` 107 / 123 / 126 / 160）

```cpp
FPrimaryAssetId(FPrimaryAssetType(ULyraExperienceDefinition::StaticClass()->GetFName()), FName(*ExperienceFromOptions))
FPrimaryAssetId::ParseTypeAndName(ExperienceFromCommandLine)
FPrimaryAssetId(FPrimaryAssetType("LyraExperienceDefinition"), FName("B_LyraDefaultExperience"))
```

### ⑥ 优先级链（`.cpp` 88~165）★ 本文件核心

```text
1. OptionsString（URL 参数）
2. DeveloperSettings.ExperienceOverride（仅 PIE）
3. 命令行 -Experience=
4. WorldSettings.GetDefaultGameplayExperience()
5. AssetManager.GetPrimaryAssetData 查不到 → 清空 + 打错误
6. TryDedicatedServerLogin() → true 就 return
7. 兜底 B_LyraDefaultExperience
→ OnMatchAssignmentGiven(id, source)
```

入口 `.cpp` 85 行：`SetTimerForNextTick(this, &ThisClass::HandleMatchAssignmentIfNotExpectingOne)` —— **两形参形式**（对比 S08 06 号的单形参 `SetTimerForNextTick(Delegate)`）。

### ⑦ 专用服务器三件套（`.cpp` 167~287）

- `AddDynamic` / `RemoveDynamic`（**DYNAMIC 委托**的绑定方式，与 `AddUObject` 不同）
- 回调必须带 `UFUNCTION()`（`.h` 83 行）
- 条件：`GameInstance && World && NetMode == NM_DedicatedServer && World->URL.Map == DefaultMap`
- `Handle->WaitUntilComplete();` —— **无实参版**

### ⑧ `ControllerCanRestart` / `PlayerCanRestart_Implementation`（`.cpp` 421~450）

- `PlayerCanRestart_Implementation` 只转调 `ControllerCanRestart`
- 判断用 `Controller->IsPendingKillPending()`（不是 `IsValid()`）

### ⑨ 出生点交给 `ULyraPlayerSpawningManagerComponent`（`.cpp` 403 / 413 / 444）

- 挂在 `GameState` 上；找不到就退回 `Super::`
- `ShouldSpawnAtStartSpot` 恒返回 false

### ⑩ `SpawnDefaultPawnAtTransform_Implementation`（`.cpp` 345~383）

```cpp
FActorSpawnParameters SpawnInfo;
SpawnInfo.Instigator = GetInstigator();
SpawnInfo.ObjectFlags |= RF_Transient;	// Never save the default player pawns into a map.
SpawnInfo.bDeferConstruction = true;
```

- `RF_Transient`：不把默认 Pawn 存进地图
- `bDeferConstruction = true` → 设好 PawnData 再 `FinishSpawning(SpawnTransform)`

### ⑪ 两种 TimerManager 写法并存

- `.cpp` 85 行：`GetWorld()->GetTimerManager()`
- `.cpp` 478 / 482 行：`GetWorldTimerManager()`

### ⑫ `FConstPlayerControllerIterator`（`.cpp` 310）

```cpp
for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
```

### ⑬ `FParse::Value` / `FCommandLine::Get()`（`.cpp` 121 / 200 / 201）

```cpp
FParse::Value(FCommandLine::Get(), TEXT("Experience="), ExperienceFromCommandLine)
```

### ⑭ `World->IsPlayInEditor()`（`.cpp` 111）

### ⑮ **空白字符位置**（照抄别格式化掉）

```text
.h 第 72 行：`protected:` 行尾一个 Tab
.h 第 69 行：注释行行尾一个空格
.cpp 空白行带 Tab（源文件行号）：196 / 233 / 245 / 259 / 284 / 407
.cpp 行尾带 Tab（源文件行号）：349 / 456 / 506
```

---

## 三、内部结构全景

```text
LyraGameMode.h（85 行 / 含注释 130 行）
├─ #pragma once（3）
├─ #include "ModularGameMode.h"（5）
├─ #include "LyraGameMode.generated.h"（7）
├─ 12 个前置声明（9~20）★ 含枚举前置声明
├─ /** 块注释 */（22~26）
├─ DECLARE_MULTICAST_DELEGATE_TwoParams（27）★
├─ /** 块注释 */（29~33）
├─ UCLASS(Config = Game, Meta = (ShortTooltip = ...))（34）
├─ class ALyraGameMode : public AModularGameModeBase（35~85）
│  ├─ GENERATED_BODY()（37）
│  ├─ public:（39）构造函数（41）+ GetPawnDataForController（43~44）
│  │  ├─ AGameModeBase 接口 12 个 override（46~59）
│  │  ├─ RequestPlayerRestartNextFrame（61~64）
│  │  ├─ ControllerCanRestart（66~67）
│  │  └─ 委托成员（69~70）
│  └─ protected:（72，★ 行尾 Tab）
│     ├─ OnExperienceLoaded / IsExperienceLoaded（73~74）
│     ├─ OnMatchAssignmentGiven / HandleMatchAssignmentIfNotExpectingOne（76~78）
│     └─ TryDedicatedServerLogin / HostDedicatedServerMatch / OnUserInitialized（80~84）
└─ };

LyraGameMode.cpp（522 行 / 含注释 733 行）
├─ 27 个 include（3~29）★ 7 个悬空
├─ UE_INLINE_GENERATED_CPP_BY_NAME（31）
├─ 构造函数（33~43）
├─ GetPawnDataForController（45~78）
├─ InitGame（80~86）
├─ HandleMatchAssignmentIfNotExpectingOne（88~165）
├─ TryDedicatedServerLogin（167~191）
├─ HostDedicatedServerMatch（193~264）
├─ OnUserInitializedForDedicatedServer（266~287）
├─ OnMatchAssignmentGiven（289~303）
├─ OnExperienceLoaded（305~321）
├─ IsExperienceLoaded（323~330）
├─ GetDefaultPawnClassForController_Implementation（332~343）
├─ SpawnDefaultPawnAtTransform_Implementation（345~383）
├─ ShouldSpawnAtStartSpot（385~389）
├─ HandleStartingNewPlayer_Implementation（391~399）
├─ ChoosePlayerStart_Implementation（401~409）
├─ FinishRestartPlayer（411~419）
├─ PlayerCanRestart_Implementation（421~424）
├─ ControllerCanRestart（426~450）
├─ InitGameState（452~460）
├─ GenericPlayerInitialization（462~467）
├─ RequestPlayerRestartNextFrame（469~484）
├─ UpdatePlayerStartSpot（486~491）
└─ FailedToRestartPlayer（493~522）
```

---

## 四、依赖分析

| include（`.cpp` 行） | 什么 | 状态 |
|---|---|---|
| 4 `AssetRegistry/AssetData.h` | `FAssetData` | ✅ |
| 5 `Engine/GameInstance.h` / 6 `Engine/World.h` | 引擎 | ✅ |
| 7 `LyraLogChannels.h` | `LogLyra` / `LogLyraExperience` | ✅ S00 |
| 8 `Misc/CommandLine.h` | `FParse` / `FCommandLine` | ✅ |
| 9 `System/LyraAssetManager.h` | S07 03 | ✅ |
| 10 `LyraGameState.h` | S08 08 | ✅ |
| 11 `System/LyraGameSession.h` | S07 05 | ✅ |
| **12** `Player/LyraPlayerController.h` | `ALyraPlayerController` | ⚠️ **S12** |
| **13** `Player/LyraPlayerBotController.h` | `ALyraPlayerBotController` | ⚠️ **S12** |
| **14** `Player/LyraPlayerState.h` | `ALyraPlayerState` | ⚠️ **S12** |
| **15** `Character/LyraCharacter.h` | `ALyraCharacter` | ⚠️ **S11** |
| **16** `UI/LyraHUD.h` | `ALyraHUD` | ⚠️ **S18** |
| **17** `Character/LyraPawnExtensionComponent.h` | `ULyraPawnExtensionComponent` | ⚠️ **S11** |
| 18 `Character/LyraPawnData.h` | `ULyraPawnData` | ✅ S06 |
| 19~22 `GameModes/*.h` | S08 01 / 03 / 05 / 07 | ✅ |
| 23 `Kismet/GameplayStatics.h` | `UGameplayStatics` | ✅ |
| 24 `Development/LyraDeveloperSettings.h` | `ULyraDeveloperSettings` | ⚠️ 待确认 |
| **25** `Player/LyraPlayerSpawningManagerComponent.h` | `ULyraPlayerSpawningManagerComponent` | ⚠️ **S12** |
| 26~27 CommonUser / CommonSession 插件 | `UCommonUserSubsystem` / `UCommonSessionSubsystem` | ✅ |
| 28 `TimerManager.h` / 29 `GameMapsSettings.h` | 引擎 | ✅ |

> ⚠️ **7 个悬空 include（12/13/14/15/16/17/25）**：全部无条件 include → 本轮 `.cpp` 现在编不过，等 S11 / S12 / S18。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 20 行枚举前置声明**必须带 `: uint8`**。
3. ⚠️ `.h` 27 行 `DECLARE_MULTICAST_DELEGATE_TwoParams` + 两处 `/*参数名*/` 保留。
4. ⚠️ `.h` 34 行 `Meta = (ShortTooltip = "...")` —— **`Meta` 大写 M**。
5. ⚠️ `.h` **72 行 `protected:` 行尾有 Tab**；69 行注释行尾有空格。
6. ⚠️ `.cpp` 36~42 行 7 个类属性赋值。
7. ⚠️ `.cpp` 85 行 `SetTimerForNextTick(this, &ThisClass::...)` **两形参**。
8. ⚠️ `.cpp` 179 / 273 行 `AddDynamic` / `RemoveDynamic`。
9. ⚠️ `.cpp` 215 行 `WaitUntilComplete();` 无实参。
10. ⚠️ `.cpp` 6 处空白行带 Tab + 3 处行尾 Tab（源文件 196/233/245/259/284/407、349/456/506）。
11. 敲完说「下一步」→ 剔注释逐字比对 → 发第 10 轮 `LyraBotCreationComponent.h` + `.cpp`（63 + 182 行，**S08 收官**）。

---

## 六、本文件在项目里的位置

```text
现在：一局游戏的开局总导演（决定 Experience + 生成玩家 + 出生点 + 重启）
往后：
├─ 10 LyraBotCreationComponent（S08 最后一轮）
├─ S11 LyraCharacter / ULyraPawnExtensionComponent（本轮悬空依赖）
├─ S12 Player 类（本轮悬空依赖：PC / BotController / PS / SpawningManager）
└─ S18 UI（ALyraHUD）
```

---

**下一步**：第 10 轮 `Source\LyraGame\GameModes\LyraBotCreationComponent.h` + `.cpp`（63 + 182 行，**S08 收官**）。