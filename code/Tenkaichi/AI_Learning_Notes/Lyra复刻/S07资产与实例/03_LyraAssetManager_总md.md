# 03 — `System\LyraAssetManager.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\System\LyraAssetManager.h`（**171 行**）+ `.cpp`（**273 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\System\LyraAssetManager.h` + `.cpp`
> **⚠️ S07 第 3 轮 —— 本阶段的「总调度」**（`.h` 171 + `.cpp` 273，S07 第二大的一轮）。
> **⚠️ 目录已存在**：`Source\LyraGame\System\`。
> **⚠️ 全工程第一次：`UCLASS(Config = Game)`、`UPROPERTY(Config)`、`SCOPED_BOOT_TIMING`、`FScopedSlowTask`、`STARTUP_JOB_WEIGHTED` 宏、模板函数实现放 .h**。
> **⚠️ 建完本轮后，S06 的 `LyraGameData.cpp` 有 6 行临时注释可以恢复**（见 `编译通过临时注释`）。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**游戏启动的总调度台** —— 管资产加载、跑启动任务、给加载界面喂进度。

```text
游戏启动时，引擎会调 UAssetManager::StartInitialLoading()
Lyra 重写了它：

├─ StartInitialLoading()（.cpp 106~122）
│   ├─ Super::StartInitialLoading()      ← 父类先扫描全部资产
│   ├─ STARTUP_JOB(InitializeGameplayCueManager())   ← 排任务 1（权重 1）
│   ├─ STARTUP_JOB_WEIGHTED(GetGameData(), 25.f)     ← 排任务 2（权重 25）
│   └─ DoAllStartupJobs()                ← 把任务全部跑完
│
└─ DoAllStartupJobs()（.cpp 193~246）
    ├─ 专用服务器：直接跑（不需进度）
    └─ 客户端：给每个任务绑进度回调 → 跑 → 解绑
               把子进度换算成总进度 → UpdateInitialGameContentLoadPercent()

另外还负责：
├─ Get()（单例）：从 GEngine->AssetManager Cast 取自己
├─ GetAsset<T> / GetSubclass<T>：按软指针同步加载资产（模板函数）
├─ 缓存表 GameDataMap：GetOrLoadTypedGameData<T> 先用它查
└─ 调试命令 Lyra.DumpLoadedAssets
```

**为什么它必须最早建**：

```text
S08 的 LyraGameMode / LyraGameState 全都要调 ULyraAssetManager::Get()
S12 的 LyraPlayerController 要 ULyraGameInstance 提供
S06 的 LyraGameData.cpp 有 6 行临时注释（等 LyraAssetManager.h 补上才恢复）
```

---

## 二、十六个设计要点

### ① `struct FLyraBundles { static const FName Equipped; }`（`.h` 15~18 / `.cpp` 18）

```cpp
struct FLyraBundles
{
	static const FName Equipped;
};
// .cpp
const FName FLyraBundles::Equipped("Equipped");
```

- 纯 C++ struct（不是 USTRUCT），只在 .h 声明静态成员；**定义在 .cpp 第 18 行**
- 静态成员必须有定义（否则链接 `LNK2001`）
- `FName` 不是字面量类型 → 不能 `constexpr`

### ② `UCLASS(Config = Game)`（`.h` 28 行）

- 第一个带 `Config` 说明符的 UCLASS
- 让本类里 `UPROPERTY(Config)` 字段从 `DefaultGame.ini` 读
- 写法：`Config = Game` 等号两边**有空格**

### ③ 两个模板函数「声明在类里、定义在 .h 文件尾」（`.h` 41~46 / 121~171）

```cpp
template<typename AssetType>
static AssetType* GetAsset(const TSoftObjectPtr<AssetType>& AssetPointer, bool bKeepInMemory = true);
```

- **模板定义必须放 .h**（放 .cpp 别的编译单元看不到实现 → 链接失败）
- `GetAsset` ↔ `GetSubclass` 对照：

| | `GetAsset` | `GetSubclass` |
|---|---|---|
| 形参 | `TSoftObjectPtr<AssetType>` | `TSoftClassPtr<AssetType>` |
| 返回 | `AssetType*` | `TSubclassOf<AssetType>` |
| Cast | `Cast<AssetType>` | `Cast<UClass>` |
| 失败提示 | `"Failed to load asset [%s]"` | `"Failed to load asset class [%s]"` |

### ④ 模板方法 `GetOrLoadTypedGameData`（`.h` 55~65）

```cpp
if (TObjectPtr<UPrimaryDataAsset> const * pResult = GameDataMap.Find(GameDataClass::StaticClass()))
{
	return *CastChecked<GameDataClass>(*pResult);
}
return *CastChecked<const GameDataClass>(LoadGameDataOfClass(...));
```

- 返回 **const 引用**（不是指针）
- 先查缓存 `GameDataMap`（key 用 `StaticClass()`），没命中走 `LoadGameDataOfClass` 阻塞加载
- **`TObjectPtr<UPrimaryDataAsset> const *`** —— 指针本身 const（不是指向 const）

### ⑤ 三种 `UPROPERTY` 写法（`.h` 86 / 90 / 113 行）

| 行 | 说明符 | 含义 |
|---|---|---|
| 86 / 94 | `UPROPERTY(Config)` | 从 ini 读 |
| **90** | `UPROPERTY(Transient)` | **首字母大写**（02/24 号是小写！） |
| 113 | `UPROPERTY()` 空括号 | 只注册反射 |

★ 第 114 行 `TSet<TObjectPtr<const UObject>>` —— 元素是「指向 const UObject 的 TObjectPtr」
★ 第 117 行 `FCriticalSection` 没有 UPROPERTY（不是反射类型）

### ⑥ `FCriticalSection` + `FScopeLock`（`.h` 117 / `.cpp` 88）

- 与 02 号同款 RAII 锁
- `AddLoadedAsset` 可能被加载线程调用 → 必须加锁

### ⑦ `STARTUP_JOB_WEIGHTED` / `STARTUP_JOB` 宏（`.cpp` 30~31）★

```cpp
#define STARTUP_JOB_WEIGHTED(JobFunc, JobWeight) StartupJobs.Add(FLyraAssetManagerStartupJob(#JobFunc, [this](const FLyraAssetManagerStartupJob& StartupJob, TSharedPtr<FStreamableHandle>& LoadHandle){JobFunc;}, JobWeight))
#define STARTUP_JOB(JobFunc) STARTUP_JOB_WEIGHTED(JobFunc, 1.f)
```

- `#JobFunc` = **字符串化**：把 `InitializeGameplayCueManager()` 变字符串当任务名
- `[this](...){JobFunc;}` = 任务本体 lambda
- 两个宏：`STARTUP_JOB` 权重固定 `1.f`；`STARTUP_JOB_WEIGHTED` 指定权重
- **第 30 行是一整行**（源项目原文不换行）

### ⑧ `FAutoConsoleCommand`（`.cpp` 22~26，与 02 号对比）

| | 02 号 | 03 号（本轮） |
|---|---|---|
| 委托类型 | `FConsoleCommandWithArgsDelegate` | **`FConsoleCommandDelegate`** |
| 回调签名 | `void(const TArray<FString>&)` | **`void()`** |
| 闭括号写法 | 同一行 | **换行 + `);`** |

### ⑨ 三个计时宏（`.cpp` 108 / 126 / 148 / 158 / 195 / 267）★

| 宏 | 用途 |
|---|---|
| `SCOPED_BOOT_TIMING(名字)` | 启动阶段耗时统计 |
| `DECLARE_SCOPE_CYCLE_COUNTER(名字, STAT_xxx, STATGROUP)` | 性能计数器 |
| `SCOPE_LOG_TIME_IN_SECONDS(名字, nullptr)` | 作用域结束打秒数日志 |

### ⑩ `FScopedSlowTask`（`.cpp` 152~155 / 259~262）★ 全工程首次

```cpp
FScopedSlowTask SlowTask(0, FText::Format(NSLOCTEXT("LyraEditor", "BeginLoadingGameDataTask", "Loading GameData {0}"), FText::FromName(DataClass->GetFName())));
SlowTask.MakeDialog(bShowCancelButton, bAllowInPIE);
```

- 编辑器里显示「慢任务进度对话框」（全在 `#if WITH_EDITOR` 里）
- `NSLOCTEXT(命名空间, key, 文本)` 三参拼 FText

### ⑪ `if (GIsEditor)` 是**运行时判断**（`.cpp` 161 行）

- 不是 `#if WITH_EDITOR`（编译期）
- 编辑器走同步加载，非编辑器走异步句柄

### ⑫ `LoadPrimaryAssetsWithType` + `Handle->WaitUntilComplete(0.0f, false)`（`.cpp` 168~175）

- 与 01 号同款句柄用法
- `GetLoadedAsset()` 取加载结果

### ⑬ 失败处理工具层次（`.cpp` 86 / 134 / 160 / 60 / 64）

| 工具 | 失败时 |
|---|---|
| `check(...)` | 崩溃 |
| `ensureAlways(...)` | 打日志继续 |
| `ensureAlwaysMsgf(cond, fmt, ...)` | 打日志（带格式化消息）继续 |
| `CastChecked<T>(...)` | 断言崩溃 |

### ⑭ `FScopeLogTime` + `TUniquePtr`（`.cpp` 59~64）

- `MakeUnique<FScopeLogTime>(... , nullptr, FScopeLogTime::ScopeLog_Seconds)`
- 第 1 实参 `*FString::Printf(...)` —— 传 `TCHAR*`

### ⑮ `GEngine->AssetManager` 取单例（`.cpp` 40~53）

- `Cast<ULyraAssetManager>(GEngine->AssetManager)` 成功 → `return *Singleton`
- 失败 → `UE_LOG(Fatal, ...)`（会崩）+ 兜底 `return *NewObject<...>()`

### ⑯ `StartupJobs.Empty()` 收尾（`.cpp` 243）

- 跑完清空队列 + 打一条总耗时日志（`%.2f`）

---

## 三、内部结构全景

```text
LyraAssetManager.h（171 行代码 / 241 行含注释）
├─ 版权注释（1）
├─ #pragma once（3）
├─ #include "Engine/AssetManager.h"（5）
├─ #include "LyraAssetManagerStartupJob.h"（6）
├─ #include "Templates/SubclassOf.h"（7）
├─ #include "LyraAssetManager.generated.h"（8）★ 必须最后
├─ class UPrimaryDataAsset;（10）
├─ class ULyraGameData;（12）
├─ class ULyraPawnData;（13）
├─ struct FLyraBundles（15~18）
├─ 块注释 ULyraAssetManager（21~27）★ 已译中文
├─ UCLASS(Config = Game)（28）
├─ class ULyraAssetManager : public UAssetManager（29~118）
│  ├─ public: 构造函数 + Get + 两个模板 + Dump + 两个 Get（33~52）
│  ├─ protected: GetOrLoadTypedGameData 模板方法（54~65）
│  ├─ protected: 两个 static + AddLoadedAsset + 两个 override（68~81）
│  ├─ protected: 三个字段（86~95）
│  ├─ private: 三个函数 + StartupJobs（97~108）
│  └─ private: 【Tab 空行】（111）+ 两个字段（113~117）
├─ 模板函数 GetAsset 实现（121~145）
└─ 模板函数 GetSubclass 实现（147~171）

LyraAssetManager.cpp（273 行代码 / 392 行含注释）
├─ 版权注释（1）
├─ 13 个 include（3~14）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（16）
├─ const FName FLyraBundles::Equipped("Equipped");（18）
├─ ////// 分隔线（20）★ 70 斜杠
├─ static FAutoConsoleCommand（22~26）
├─ ////// 分隔线（28）
├─ 两个 #define 宏（30~31）
├─ ////// 分隔线（33）
├─ 构造函数（35~38）
├─ Get()（40~53）
├─ SynchronousLoadAsset（55~76）
├─ ShouldLogAssetLoads（78~82）
├─ AddLoadedAsset（84~91）
├─ DumpLoadedAssets（93~104）
├─ StartInitialLoading（106~122）
├─ InitializeGameplayCueManager（124~131）
├─ GetGameData（134~137）
├─ GetDefaultPawnData（139~142）
├─ LoadGameDataOfClass（144~190）
├─ DoAllStartupJobs（193~246）
├─ UpdateInitialGameContentLoadPercent（248~251）
└─ #if WITH_EDITOR PreBeginPIE（253~273）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `Engine/AssetManager.h` | `UAssetManager` 基类 | 引擎 | ✅ |
| `LyraAssetManagerStartupJob.h` | `FLyraAssetManagerStartupJob` | **S07 第 1 轮已建** | ✅ |
| `Templates/SubclassOf.h` | `TSubclassOf` | 引擎 | ✅ |
| `LyraLogChannels.h` | `LogLyra` | **S00 已建** | ✅ |
| `LyraGameplayTags.h` | 全局标签 | **S00 已建** | ✅ |
| `LyraGameData.h` | `ULyraGameData` | **S06 已建** | ✅ |
| `Character/LyraPawnData.h` | `ULyraPawnData` | **S06 已建** | ✅ |
| `AbilitySystem/LyraGameplayCueManager.h` | `ULyraGameplayCueManager` | **S07 第 2 轮已建** | ✅ |
| `System/LyraAssetManagerStartupJob.h` | 同 6 行 | 同 | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。
> ★ **建完本轮后，S06 的 `LyraGameData.cpp` 6 行临时注释可恢复**（它依赖 `LyraAssetManager.h`）。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），无 json。
2. ⚠️ **`.h` 第 111 行一个 Tab 的空行** —— 别写成纯空行。
3. ⚠️ **`.h` 第 90 行 `UPROPERTY(Transient)` 首字母大写**（对比 02/24 号小写）。
4. ⚠️ **`.h` 第 121~171 行两个模板函数实现放 .h 文件尾** —— 不是放 .cpp。
5. ⚠️ **`.cpp` 第 30 行宏是一整行**（源项目原文不换行）。
6. ⚠️ **`.cpp` 三条 `//////` 分隔线**（第 20 / 28 / 33 行，各 70 斜杠）。
7. ⚠️ **`.cpp` 第 161 行 `if (GIsEditor)` 是运行时判断**，不是 `#if`。
8. ⚠️ **第 25 行 `FConsoleCommandDelegate`（无参数）**，与 02 号带参数委托不同。
9. 敲完说「下一步」→ 剔注释逐字比对 → 通过后**可恢复 `LyraGameData.cpp` 的 6 行临时注释** → 再发第 4 轮 `System\LyraGameEngine.h` + `.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：游戏启动的总调度台
往后：
├─ S08 LyraGameMode / LyraGameState / LyraExperienceManager 大量调用本类
├─ S12 LyraPlayerController 要 ULyraGameInstance（第 6 轮）
└─ S07 依赖链（01 → 02 → 03 → 04/05/06）：
   01 LyraAssetManagerStartupJob     ✅
   02 LyraGameplayCueManager         ✅（含 cpp json）
   03 LyraAssetManager               ← 本轮
   04 LyraGameEngine / 05 LyraGameSession / 06 LyraGameInstance  ⬜
```

---

**下一步**：第 4 轮 `Source\LyraGame\System\LyraGameEngine.h` + `.cpp`（25 + 19 行，最小重写：只重写 `Init`）。