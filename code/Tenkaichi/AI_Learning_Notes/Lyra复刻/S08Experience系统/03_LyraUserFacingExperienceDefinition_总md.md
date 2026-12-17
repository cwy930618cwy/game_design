# 03 — `GameModes\LyraUserFacingExperienceDefinition.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraUserFacingExperienceDefinition.h`（**75 行**）+ `.cpp`（**50 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraUserFacingExperienceDefinition.h` + `.cpp`
> **⚠️ S08 第 3 轮**（目录 `Source\LyraGame\GameModes\` 已存在）。
> **⚠️ 全工程首次出现 `meta=(AllowedTypes="...")`、`UFUNCTION(BlueprintCallable, BlueprintPure=false, meta = (WorldContext = ...))`**。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**菜单上的那张「推荐卡片」** —— 前端界面展示的标题 / 副标题 / 描述 / 图标 / 加载界面，以及「点了这张卡要开什么图、哪个 Experience、最多几个人」。

```text
ULyraUserFacingExperienceDefinition（UPrimaryDataAsset 数据资产）
│
├─ 界面展示：TileTitle / TileSubTitle / TileDescription / TileIcon / LoadingScreenWidget
├─ 展示开关：bShowInFrontEnd / bIsDefaultExperience
├─ 游戏设置：MapID / ExperienceID / ExtraArgs / MaxPlayerCount / bRecordReplay
└─ 唯一函数：CreateHostingRequest(WorldContextObject) → UCommonSession_HostSessionRequest*
```

**为什么它跟 01 号不同**：01 号的 `ULyraExperienceDefinition` 是「玩法本身的内容」；本轮是「**给玩家看、用来开一局**」的描述 —— 两者用 `ExperienceID` 关联起来。

---

## 二、十个要点

### ① `UCLASS(BlueprintType)`（`.h` 17）

- 只有 `BlueprintType` —— **没有 `Const`（01 号有）、也没有 `NotBlueprintable`（02 号有）**

### ② 12 个 `UPROPERTY` 字段（`.h` 23~69）

| 字段 | 类型 | 默认值 | Category |
|---|---|---|---|
| `MapID` | `FPrimaryAssetId` | — | `Experience` + `meta=(AllowedTypes="Map")` |
| `ExperienceID` | `FPrimaryAssetId` | — | `Experience` + `meta=(AllowedTypes="LyraExperienceDefinition")` |
| `ExtraArgs` | `TMap<FString, FString>` | — | `Experience` |
| `TileTitle` | `FText` | — | `Experience` |
| `TileSubTitle` | `FText` | — | `Experience` |
| `TileDescription` | `FText` | — | `Experience` |
| `TileIcon` | `TObjectPtr<UTexture2D>` | — | `Experience` |
| `LoadingScreenWidget` | `TSoftClassPtr<UUserWidget>` | — | **`LoadingScreen`** |
| `bIsDefaultExperience` | `bool` | `false` | `Experience` |
| `bShowInFrontEnd` | `bool` | **`true`** | `Experience` |
| `bRecordReplay` | `bool` | `false` | `Experience` |
| `MaxPlayerCount` | `int32` | `16` | `Experience` |

★ `bShowInFrontEnd` 默认 `true`（唯一 true）—— 别写反。

### ③ `meta=(AllowedTypes="...")`（`.h` 24 / 28）★ 全工程首次

- 编辑器下拉框只允许选指定类型的主资产
- 第 24 行 `meta=(AllowedTypes=...)`（等号前后**无空格**）

### ④ `UFUNCTION(... meta = (WorldContext = ...))`（`.h` 73）★ 全工程首次

```cpp
UFUNCTION(BlueprintCallable, BlueprintPure=false, meta = (WorldContext = "WorldContextObject"))
UCommonSession_HostSessionRequest* CreateHostingRequest(const UObject* WorldContextObject) const;
```

- `BlueprintPure=false`：显式声明不是纯函数（有副作用）
- `meta = (WorldContext = "WorldContextObject")`：蓝图自动从当前蓝图取世界
- ★ 第 73 行 `meta = (...)` 等号前后**有空格**（对比第 24 行无空格）—— 源项目两种风格并存

### ⑤ 6 个前置声明（`.h` 9~14）

```cpp
class FString;              // ★ FString 用 class 前置声明（源项目原文）
class UCommonSession_HostSessionRequest;
class UObject;
class UTexture2D;
class UUserWidget;
struct FFrame;              // ★ 本文件完全用不到（Epic 模板残留）
```

### ⑥ `.cpp` 第 9 行悬空 include ⚠️

```cpp
#include "Replays/LyraReplaySubsystem.h"
```

- `Replays\LyraReplaySubsystem.h` 现在还没有（**S21 才建**）
- 无条件 include → **本轮 `.cpp` 现在编不过**，等 S21 补齐

### ⑦ `GEngine->GetWorldFromContextObject`（`.cpp` 18）

```cpp
UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull);
UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
```

### ⑧ 三目 + if 初始化语句（`.cpp` 22）

```cpp
if (UCommonSessionSubsystem* Subsystem = GameInstance ? GameInstance->GetSubsystem<UCommonSessionSubsystem>() : nullptr)
{
	Result = Subsystem->CreateOnlineHostSessionRequest();
}
```

### ⑨ 兜底 `NewObject`（`.cpp` 27~33）

```cpp
if (!Result)
{
	Result = NewObject<UCommonSession_HostSessionRequest>();
	Result->OnlineMode = ECommonSessionOnlineMode::Online;
	Result->bUseLobbies = true;
}
```

### ⑩ 填参数（`.cpp` 34~46）

```cpp
Result->MapID = MapID;
Result->ModeNameForAdvertisement = UserFacingExperienceName;
Result->ExtraArgs = ExtraArgs;
Result->ExtraArgs.Add(TEXT("Experience"), ExperienceName);
Result->MaxPlayerCount = MaxPlayerCount;
if (ULyraReplaySubsystem::DoesPlatformSupportReplays())
{
	if (bRecordReplay) { Result->ExtraArgs.Add(TEXT("DemoRec"), FString()); }
}
```

---

## 三、内部结构全景

```text
LyraUserFacingExperienceDefinition.h（75 行 / 含注释 104 行）
├─ #pragma once（3）
├─ #include "Engine/DataAsset.h"（5）
├─ #include "LyraUserFacingExperienceDefinition.generated.h"（7）★ 必须最后
├─ 6 个前置声明（9~14）
├─ /** 块注释 */（16）★ 已译中文
├─ UCLASS(BlueprintType)（17）
├─ class ULyraUserFacingExperienceDefinition : public UPrimaryDataAsset（18~75）
│  ├─ GENERATED_BODY()（20）
│  ├─ public:（22）12 个字段（23~69）
│  └─ public:（71）UFUNCTION CreateHostingRequest（73~74）
└─ };

LyraUserFacingExperienceDefinition.cpp（50 行 / 含注释 78 行）
├─ #include "LyraUserFacingExperienceDefinition.h"（3）
├─ 6 个 include（4~9）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（11）
└─ CreateHostingRequest（13~49）
   ├─ 【Tab 空行】第 21 行
   ├─ 三目取子系统（22~25）
   ├─ 兜底 NewObject（27~33）
   ├─ 填参数（34~38）
   └─ 回放分支（40~46）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `Engine/DataAsset.h` | `UPrimaryDataAsset` 基类 | 引擎 | ✅ |
| `CommonSessionSubsystem.h` | `UCommonSessionSubsystem` / `UCommonSession_HostSessionRequest` | CommonSession 插件 | ✅ |
| `Engine/GameInstance.h` / `Engine/Engine.h` | `UGameInstance` / `GEngine` | 引擎 | ✅ |
| `Containers/UnrealString.h` / `UObject/NameTypes.h` | `FString` / `FPrimaryAssetName` | 引擎 | ✅ |
| `Replays/LyraReplaySubsystem.h` | `ULyraReplaySubsystem` | **S21 才建** | ⚠️ **悬空** |

> ⚠️ **本轮 `.cpp` 现在编不过**（缺 `LyraReplaySubsystem.h`）—— 属路线刻意偏差，等 S21 补齐。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 14 行 `struct FFrame;` —— 用不到但照抄。
3. ⚠️ `.h` 24 / 28 行 `meta=(AllowedTypes="...")` 等号**无空格**；73 行 `meta = (...)` **有空格**。
4. ⚠️ `.h` 52 行 `Category=LoadingScreen` —— 与其它 9 个 `Experience` 不同。
5. ⚠️ `.h` 61 行 `bool bShowInFrontEnd = true;` —— 唯一 true。
6. ⚠️ `.h` 71 行 `public:` 第二次出现。
7. ⚠️ `.cpp` **第 21 行是一个 Tab 空行**。
8. ⚠️ `.cpp` 第 9 行 `Replays/LyraReplaySubsystem.h` 悬空 → 本轮先编不过。
9. 敲完说「下一步」→ 剔注释逐字比对 → 发第 4 轮 `LyraExperienceManager.h` + `.cpp`（31 + 54 行）。

---

## 六、本文件在项目里的位置

```text
现在：前端「推荐卡片」（展示 + 开局参数）
往后：
├─ 04 LyraExperienceManager（UEngineSubsystem：管理 Experience 列表加载）
├─ 05 LyraExperienceManagerComponent（GameStateComponent：真正加载 Experience）
└─ 06 AsyncAction_ExperienceReady（等待 Experience 加载完毕）
```

---

**下一步**：第 4 轮 `Source\LyraGame\GameModes\LyraExperienceManager.h` + `.cpp`（31 + 54 行）。