# 07 — `GameModes\LyraWorldSettings.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraWorldSettings.h`（**43 行**）+ `.cpp`（**54 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraWorldSettings.h` + `.cpp`
> **⚠️ S08 第 7 轮**。
> **⚠️ 全工程首次出现**：`AWorldSettings` 子类、`FMessageLog` / `FUObjectToken` / `TActorIterator`、`public:` 出现三次。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**每张地图自带的「玩法说明书」** —— 引擎给每张地图自动创建一个 `WorldSettings`，Lyra 把它换成自己的子类，于是编辑器 World Settings 面板里多出「默认用哪个 Experience」。

```text
地图（.umap）
└─ WorldSettings（引擎自动创建，编辑器里可换成 ALyraWorldSettings）
   ├─ DefaultGameplayExperience : TSoftClassPtr<ULyraExperienceDefinition>
   │     ← 服务器打开这张图时默认加载哪个 Experience
   └─ ForceStandaloneNetMode（仅编辑器数据）← PIE 时强制单机

GetDefaultGameplayExperience() → FPrimaryAssetId
   ← 把软类指针转成主资产 ID，供 ExperienceManagerComponent 用
```

---

## 二、八个要点

### ① `AWorldSettings` 子类（`.h` 14）

```cpp
class LYRAGAME_API ALyraWorldSettings : public AWorldSettings
```

- **全工程第一次继承 `AWorldSettings`**
- `#include "GameFramework/WorldSettings.h"`
- `A` 前缀（`AActor` 派生）
- 带 `LYRAGAME_API`（同 S07 06 号的 `ULyraGameInstance`）

### ② 构造函数**没有**默认值（`.h` 20）★

```cpp
ALyraWorldSettings(const FObjectInitializer& ObjectInitializer);
```

| 轮 | 构造函数声明 |
|---|---|
| S07 02/03/06、S08 05/06 | `... = FObjectInitializer::Get()` |
| **07（本轮）** | **无默认值** |

### ③ `public:` 出现三次（`.h` 18 / 26 / 35）★

```text
18 public:        构造函数 + CheckForErrors
26 public:        GetDefaultGameplayExperience()
30 protected:     DefaultGameplayExperience 字段
35 public:        ForceStandaloneNetMode（#if WITH_EDITORONLY_DATA 里）
```

### ④ `GetDefaultGameplayExperience()`（`.cpp` 18~32）★

```cpp
FPrimaryAssetId Result;
if (!DefaultGameplayExperience.IsNull())
{
	Result = UAssetManager::Get().GetPrimaryAssetIdForPath(DefaultGameplayExperience.ToSoftObjectPath());
	if (!Result.IsValid()) { UE_LOG(...); }
}
return Result;
```

- `IsNull()` 判空（不是 `IsValid`）
- `GetPrimaryAssetIdForPath(软路径)` 把路径转主资产 ID
- ★ **第 27 行日志文本括号未闭合**（源项目原文，照抄别补）
- ★ 第 28 行是 `UE_LOG` 的**续行**（两个实参写在下一行）

### ⑤ `FMessageLog` + `FUObjectToken` + `TActorIterator`（`.cpp` 39~50）★ 全工程首次

```cpp
FMessageLog MapCheck("MapCheck");
for (TActorIterator<APlayerStart> PlayerStartIt(GetWorld()); PlayerStartIt; ++PlayerStartIt)
{
	APlayerStart* PlayerStart = *PlayerStartIt;
	if (IsValid(PlayerStart) && PlayerStart->GetClass() == APlayerStart::StaticClass())
	{
		MapCheck.Warning()
			->AddToken(FUObjectToken::Create(PlayerStart))
			->AddToken(FTextToken::Create(FText::FromString("is a normal APlayerStart, replace with ALyraPlayerStart.")));
	}
}
```

| 工具 | 作用 |
|---|---|
| `FMessageLog MapCheck("MapCheck")` | 消息日志对象（编辑器「消息日志」面板） |
| `TActorIterator<APlayerStart>(GetWorld())` | 遍历世界里的 APlayerStart |
| `FUObjectToken::Create(...)` | 日志里的「对象链接」token |
| `FTextToken::Create(...)` | 日志里的文本 token |

- 第 44 行**精确类比较** `GetClass() == APlayerStart::StaticClass()`（子类不算）
- 注释里点名的 `ALyraPlayerStart` **S12 才建**

### ⑥ `ForceStandaloneNetMode`（`.h` 37~42）

- 包在 `#if WITH_EDITORONLY_DATA` 里
- `UPROPERTY(EditDefaultsOnly, Category=PIE)`（`Category=PIE` 无空格）
- 默认 `false`

### ⑦ `CheckForErrors` 覆写（`.h` 23 / `.cpp` 35~53）

- `#if WITH_EDITOR` 包着
- 实现：遍历玩家出生点，发现不是 Lyra 版就报 MapCheck 警告

### ⑧ `.cpp` 52 行 `//@TODO:` 已译中文

---

## 三、内部结构全景

```text
LyraWorldSettings.h（43 行 / 含注释 62 行）
├─ #pragma once（3）
├─ #include "GameFramework/WorldSettings.h"（5）
├─ #include "LyraWorldSettings.generated.h"（6）
├─ class ULyraExperienceDefinition;（8）
├─ /** 块注释 */（10~12）
├─ UCLASS()（13）
├─ class LYRAGAME_API ALyraWorldSettings : public AWorldSettings（14~43）
│  ├─ GENERATED_BODY()（16）
│  ├─ public:（18）构造函数（20）+ #if WITH_EDITOR CheckForErrors（22~24）
│  ├─ public:（26）GetDefaultGameplayExperience（28）
│  ├─ protected:（30）UPROPERTY + DefaultGameplayExperience（32~33）
│  └─ public:（35）#if WITH_EDITORONLY_DATA ForceStandaloneNetMode（37~42）
└─ };

LyraWorldSettings.cpp（54 行 / 含注释 83 行）
├─ #include "LyraWorldSettings.h"（3）
├─ 6 个 include（4~9）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（11）
├─ 构造函数（13~16）
├─ GetDefaultGameplayExperience（18~32）
└─ #if WITH_EDITOR CheckForErrors（34~54）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `GameFramework/WorldSettings.h` | `AWorldSettings` 基类 | 引擎 | ✅ |
| `GameFramework/PlayerStart.h` | `APlayerStart` | 引擎 | ✅ |
| `EngineUtils.h` | `TActorIterator` | 引擎 | ✅ |
| `Misc/UObjectToken.h` / `Logging/MessageLog.h` | 消息日志 token | 引擎 | ✅ |
| `Engine/AssetManager.h` | `UAssetManager` | 引擎 | ✅ |
| `LyraLogChannels.h` | `LogLyraExperience` | **S00 已建** | ✅ |
| `ULyraExperienceDefinition` | S08 01 号 | 已建 | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 14 行带 `LYRAGAME_API`。
3. ⚠️ `.h` 20 行构造函数**无默认值**。
4. ⚠️ `.h` **18 / 26 / 35 行 `public:` 出现三次**。
5. ⚠️ `.cpp` 27 行日志文本括号**未闭合** —— 照抄别补。
6. ⚠️ `.cpp` 28 行是 `UE_LOG` 续行（实参写在下一行）。
7. ⚠️ `.cpp` 44 行精确类比较 `== APlayerStart::StaticClass()`。
8. 敲完说「下一步」→ 剔注释逐字比对 → 发第 8 轮 `LyraGameState.h` + `.cpp`（98 + 145 行）。

---

## 六、本文件在项目里的位置

```text
现在：地图上的 WorldSettings（配默认 Experience）
往后：
├─ 08 LyraGameState（ExperienceManagerComponent 的主人）
├─ 09 LyraGameMode（开局时读本类的 GetDefaultGameplayExperience）
└─ S12 ALyraPlayerStart（.cpp 第 48 行点名要替换的那个类）
```

---

**下一步**：第 8 轮 `Source\LyraGame\GameModes\LyraGameState.h` + `.cpp`（98 + 145 行）。