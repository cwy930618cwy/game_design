# 04 — `GameModes\LyraExperienceManager.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceManager.h`（**31 行**）+ `.cpp`（**54 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraExperienceManager.h` + `.cpp`
> **⚠️ S08 第 4 轮**。
> **⚠️ 全工程首次出现**：`UEngineSubsystem`（引擎子系统）、`MinimalAPI`、`#if WITH_EDITOR ... #else ... #endif` 的「两套声明」写法、函数级 `LYRAGAME_API`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**多个 PIE 窗口共用一个插件的「借还登记簿」** —— 谁借了一次记 +1，谁还了一次记 -1，只有计数归零才允许真的卸载插件。

```text
ULyraExperienceManager（UEngineSubsystem，进程级单例）
│
└─ GameFeaturePluginRequestCountMap : TMap<FString, int32>
    插件 URL → 当前有多少个请求者

├─ NotifyOfPluginActivation(url)     → 计数 +1（FindOrAdd）
├─ RequestToDeactivatePlugin(url)    → 计数 -1（FindChecked），归零才 return true
└─ OnPlayInEditorBegun()             → 每次 PIE 开始清空计数表
```

**为什么需要它**：同一个编辑器里可能同时开多个 PIE 窗口，各自加载同一个 GameFeature 插件。只有当**最后一个**请求者也退出时，才真的停用插件 —— 否则会把别的 PIE 要用的插件卸掉。

---

## 二、十个要点

### ① `UEngineSubsystem`（`.h` 12）

```cpp
class ULyraExperienceManager : public UEngineSubsystem
```

- **全工程第一次继承 `UEngineSubsystem`**（前 3 轮都是 `UPrimaryDataAsset`）
- 引擎启动时自动创建单例，进程存活期间一直在
- 取法：`GEngine->GetEngineSubsystem<ULyraExperienceManager>()`（`.cpp` 22 / 35）
- 对比：`UGameInstanceSubsystem`（挂 GameInstance）、`UWorldSubsystem`（挂 World）

### ② `UCLASS(MinimalAPI)`（`.h` 11）★

- UHT 只导出「最少必需」符号
- 对比 `LYRAGAME_API`（导出全部）
- 写在 `UCLASS(...)` 里，不是 class 前面

### ③ 函数级 `LYRAGAME_API`（`.h` 18）★

```cpp
LYRAGAME_API void OnPlayInEditorBegun();
```

- 对比 S07 06 号的**类级** `class LYRAGAME_API ULyraGameInstance`
- 只有第 18 行这个函数加了，另两个静态函数没加

### ④ `#if WITH_EDITOR ... #else ... #endif` 两套声明（`.h` 17~25）★

```cpp
#if WITH_EDITOR
	LYRAGAME_API void OnPlayInEditorBegun();
	static void NotifyOfPluginActivation(const FString PluginURL);
	static bool RequestToDeactivatePlugin(const FString PluginURL);
#else
	static void NotifyOfPluginActivation(const FString PluginURL) {}
	static bool RequestToDeactivatePlugin(const FString PluginURL) { return true; }
#endif
```

- 编辑器构建：三个函数只有声明，实现在 `.cpp` 的 `#if WITH_EDITOR` 里
- 非编辑器构建（游戏包）：两个静态函数**在头里直接给内联空实现**
- `#else` 里的两个函数**没有分号**（已有 `{}` 函数体）
- `OnPlayInEditorBegun` 在 `#else` 里**完全没有**（编辑器专属）

### ⑤ `.cpp` 3~4 行同一个头 include 两次 ★

```cpp
#include "LyraExperienceManager.h"
#include "GameModes/LyraExperienceManager.h"
```

源项目原文，`#pragma once` 保护，**照抄别合并**。

### ⑥ `.cpp` 整段包在 `#if WITH_EDITOR` 里（`.cpp` 10~54）

- 编辑器：整段实现
- 非编辑器：`.h` 的 `#else` 内联空实现顶上 —— 两边配套

### ⑦ `GEngine->GetEngineSubsystem<T>()`（`.cpp` 22 / 35）

```cpp
ULyraExperienceManager* ExperienceManagerSubsystem = GEngine->GetEngineSubsystem<ULyraExperienceManager>();
check(ExperienceManagerSubsystem);
```

- 对比 S07 06 号的 `GetSubsystem<T>(this)`（那个是 GameInstance 的）
- 取到后直接访问 private 成员 —— 本类成员函数可以

### ⑧ `FindOrAdd` / `FindChecked` / `Remove`（`.cpp` 26 / 39 / 44）

| 函数 | 找不到时 |
|---|---|
| `FindOrAdd(Key)` | 插入默认值，返回引用 |
| `FindChecked(Key)` | **断言崩溃** |
| `Find(Key)` | 返回 nullptr |

- 返回 `int32&` 引用 → 直接 `++Count` 改表里的值

### ⑨ `ensure` + `Empty()`（`.cpp` 14~15）

```cpp
ensure(GameFeaturePluginRequestCountMap.IsEmpty());
GameFeaturePluginRequestCountMap.Empty();
```

### ⑩ 计数语义（两个静态函数）

```text
游戏内（GIsEditor == false）：
├─ NotifyOfPluginActivation → if 不成立 → 什么都不做
└─ RequestToDeactivatePlugin → 第 51 行 return true

编辑器内（GIsEditor == true）：
├─ Notify → 计数 +1（FindOrAdd）
└─ Request → 计数 -1（FindChecked）
    ├─ 归零 → Remove + return true
    └─ 还有余 → return false
```

★ `if (GIsEditor)` 是**运行时判断**，外面还包着 `#if WITH_EDITOR` 编译期开关 —— **两层开关叠加**。

---

## 三、内部结构全景

```text
LyraExperienceManager.h（31 行 / 含注释 48 行）
├─ #pragma once（3）
├─ #include "Subsystems/EngineSubsystem.h"（5）
├─ #include "LyraExperienceManager.generated.h"（6）
├─ /** 块注释 */（8~10）★ 已译中文
├─ UCLASS(MinimalAPI)（11）★ 首次
├─ class ULyraExperienceManager : public UEngineSubsystem（12~31）
│  ├─ GENERATED_BODY()（14）
│  ├─ public:（16）
│  ├─ #if WITH_EDITOR（17）
│  │  ├─ LYRAGAME_API void OnPlayInEditorBegun();（18）★ 函数级
│  │  ├─ static void NotifyOfPluginActivation(...);（20）
│  │  └─ static bool RequestToDeactivatePlugin(...);（21）
│  ├─ #else（22）
│  │  ├─ 空实现 {}（23）
│  │  └─ return true（24）
│  └─ #endif（25）
│  └─ private: TMap<FString, int32> GameFeaturePluginRequestCountMap（27~30）
└─ };

LyraExperienceManager.cpp（54 行 / 含注释 79 行）
├─ #include "LyraExperienceManager.h"（3）
├─ #include "GameModes/LyraExperienceManager.h"（4）★ 重复 include
├─ #include "Engine/Engine.h"（5）
├─ #include "Subsystems/SubsystemCollection.h"（6）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（8）
├─ #if WITH_EDITOR（10）
│  ├─ OnPlayInEditorBegun（12~16）
│  ├─ NotifyOfPluginActivation（18~29）
│  └─ RequestToDeactivatePlugin（31~52）
└─ #endif（54）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `Subsystems/EngineSubsystem.h` | `UEngineSubsystem` 基类 | 引擎 | ✅ |
| `Engine/Engine.h` | `GEngine` | 引擎 | ✅ |
| `Subsystems/SubsystemCollection.h` | 子系统注册 | 引擎 | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 11 行 `UCLASS(MinimalAPI)` —— 全工程首次。
3. ⚠️ `.h` 17~25 行 **`#if WITH_EDITOR ... #else ... #endif` 两套声明**；`#else` 的函数直接带 `{}` **不带分号**。
4. ⚠️ `.h` 18 行 **只有这一行** 带 `LYRAGAME_API`（函数级）。
5. ⚠️ `.cpp` 3~4 行 **同一个头 include 两次**（一次无前缀、一次带 `GameModes/`）—— 照抄。
6. ⚠️ `.cpp` 整个实现包在 `#if WITH_EDITOR` 里（第 10 / 54 行）。
7. ⚠️ `.cpp` 26 行 `FindOrAdd`、39 行 `FindChecked`。
8. 敲完说「下一步」→ 剔注释逐字比对 → 发第 5 轮 `LyraExperienceManagerComponent.h` + `.cpp`（102 + 467 行，**S08 最重的一轮**）。

---

## 六、本文件在项目里的位置

```text
现在：PIE 多窗口的「插件借还登记簿」（UEngineSubsystem）
往后：
├─ 05 LyraExperienceManagerComponent（GameStateComponent：真正加载 Experience 的主角）
│    会调用本类的 NotifyOfPluginActivation / RequestToDeactivatePlugin
└─ 06 AsyncAction_ExperienceReady / 07 WorldSettings / 08 GameState / 09 GameMode
```

---

**下一步**：第 5 轮 `Source\LyraGame\GameModes\LyraExperienceManagerComponent.h` + `.cpp`（102 + 467 行，S08 最重的一轮）。