# 02 — `AbilitySystem\LyraGameplayCueManager.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\LyraGameplayCueManager.h`（**79 行**）+ `.cpp`（**406 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\LyraGameplayCueManager.h` + `.cpp`
> **⚠️ S07 第 2 轮 —— S07 最重的一轮**（`.cpp` 406 行 / 含注释 610 行）。
> **⚠️ 目录已存在**：`Source\LyraGame\AbilitySystem\`（S06 已建）。
> **⚠️ 全工程第一次：`FAutoConsoleCommand` + `FAsyncGraphTaskBase` + `FScopeLock` + `FUObjectThreadContext`**。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是 **GameplayCue 的「加载调度员」**——决定每个提示特效「什么时候加载、什么时候扔掉」。

```text
GameplayCue 是什么（GAS 里的「表现」）：
├─ 技能打中 → 触发一个 GameplayCue → 播放特效 / 音效 / 屏幕震动
└─ 它是 UGameplayCueNotify_* 的类，一个项目可能几百个

问题：这几百个 Cue 什么时候加载进内存？
├─ 全部一开始加载 → 慢，内存爆
└─ 用到了才加载 → 可能卡一下 / 特效延迟

UE 默认的 UGameplayCueManager 给了几个开关：
├─ ShouldAsyncLoadRuntimeObjectLibraries()
├─ ShouldSyncLoadMissingGameplayCues()
└─ ShouldAsyncLoadMissingGameplayCues()
★ Lyra 子类重写这三个，定制自己的策略

Lyra 的做法（延迟加载）：
├─ 平时不加载 Cue；等「某个 GameplayTag 被加载」时
│   把它对应的 Cue 记进待处理队列
├─ 切回游戏线程、避开 GC → 异步预加载这个 Cue
├─ 记录「谁引用了它」（PreloadedCueReferencers）
├─ 切地图时清理失效的引用
└─ 提供控制台命令 Lyra.DumpGameplayCues 查看现状
```

**为什么有 `ELyraEditorLoadMode` 三档**：

| 档位 | 编辑器外 | 编辑器内 |
|---|---|---|
| `LoadUpfront` | 一上来全加载 | 同左（PIE 快，但慢） |
| `PreloadAsCuesAreReferenced_GameOnly` | 标签注册时异步加载 | 触发时才加载（迭代快） |
| `PreloadAsCuesAreReferenced` | 标签注册时异步加载 | 同左 |

---

## 二、十五个设计要点

### ① `UGameplayCueManager` 子类 + 四个虚函数覆写（`.h` 31~34 行）

```cpp
virtual void OnCreated() override;
virtual bool ShouldAsyncLoadRuntimeObjectLibraries() const override;
virtual bool ShouldSyncLoadMissingGameplayCues() const override;
virtual bool ShouldAsyncLoadMissingGameplayCues() const override;
```

| 函数 | 返回 | 作用 |
|---|---|---|
| `OnCreated()` | `void` | 创建时初始化（重绑延迟加载委托） |
| `ShouldAsyncLoadRuntimeObjectLibraries()` | `bool` | 运行时对象库异步加载？ |
| `ShouldSyncLoadMissingGameplayCues()` | `bool` | 缺失 Cue 同步加载？（恒 false） |
| `ShouldAsyncLoadMissingGameplayCues()` | `bool` | 缺失 Cue 异步加载？（恒 true） |

★ 注意 `OnCreated()` **没有 const**，另三个都有 const。

### ② `ELyraEditorLoadMode` 三档（`.cpp` 16~28 行）

```cpp
enum class ELyraEditorLoadMode
{
	LoadUpfront,
	PreloadAsCuesAreReferenced_GameOnly,
	PreloadAsCuesAreReferenced
};
```

★ **不是 UENUM**（纯 C++ 枚举，不进蓝图）；默认 `LoadMode = LoadUpfront`（第 37 行）。

### ③ `FAutoConsoleCommand`（`.cpp` 32~35 行）★ 全工程首次

```cpp
static FAutoConsoleCommand CVarDumpGameplayCues(
	TEXT("Lyra.DumpGameplayCues"),
	TEXT("Shows all assets that were loaded via LyraGameplayCueManager and are currently in memory."),
	FConsoleCommandWithArgsDelegate::CreateStatic(ULyraGameplayCueManager::DumpGameplayCues));
```

- 文件作用域的 `static FAutoConsoleCommand` → **构造时自动注册命令**
- 三实参：**命令名 / 帮助文本 / 回调委托**
- 回调签名 `void(const TArray<FString>& Args)`；用 `CreateStatic` 绑到静态成员

### ④ `FAsyncGraphTaskBase` + `TGraphTask`（`.cpp` 44~50 / 189 行）★ 全工程首次

```cpp
struct FGameplayCueTagThreadSynchronizeGraphTask : public FAsyncGraphTaskBase
{
	TFunction<void()> TheTask;
	FGameplayCueTagThreadSynchronizeGraphTask(TFunction<void()>&& Task) : TheTask(MoveTemp(Task)) { }
	void DoTask(ENamedThreads::Type CurrentThread, const FGraphEventRef& MyCompletionGraphEvent) { TheTask(); }
	ENamedThreads::Type GetDesiredThread() { return ENamedThreads::GameThread; }
};
```

- 继承 `FAsyncGraphTaskBase`，实现 `DoTask` + `GetDesiredThread`
- `GetDesiredThread()` 返回 `ENamedThreads::GameThread` → **把任务切回游戏线程**
- 派发：`TGraphTask<...>::CreateTask().ConstructAndDispatchWhenReady(lambda)`

### ⑤ `FScopeLock` 临界区（`.cpp` 182 / 224 行）★ 全工程首次

```cpp
FScopeLock ScopeLock(&LoadedGameplayTagsToProcessCS);
```

RAII 互斥锁，构造时 Lock、离开作用域自动 Unlock；配套成员 `FCriticalSection LoadedGameplayTagsToProcessCS;`。

### ⑥ `FUObjectThreadContext`（`.cpp` 184~185 行）★ 全工程首次

```cpp
FUObjectSerializeContext* LoadContext = FUObjectThreadContext::Get().GetSerializeContext();
UObject* OwningObject = LoadContext ? LoadContext->SerializedObject : nullptr;
```

记录「谁触发了这个标签」（`SerializedObject`），之后作为预加载的「引用者」。

### ⑦ 三个运行环境判断（`.cpp`）

| 符号 | 行 | 含义 |
|---|---|---|
| `GIsRunning` | 191 / 230 | 引擎是否还在跑（关闭中为 false） |
| `IsGarbageCollecting()` | 196 | 正在垃圾回收？ |
| `GIsEditor` | 103 / 260 / 366 | 编辑器构建？ |

### ⑧ `TWeakObjectPtr::IsStale()`（`.cpp` 238 / 293 行）

```cpp
if (!LoadedTagData.WeakOwner.IsStale())
    ProcessTagToPreload(LoadedTagData.Tag, LoadedTagData.WeakOwner.Get());
```

`IsStale()` 对象已回收；与 18 号的 TWeakObjectPtr 同款。

### ⑨ 两个 `TSet<TObjectPtr<UClass>>` + 一个 `TMap<FObjectKey, ...>`（`.h` 69~74 行）

```cpp
UPROPERTY(transient)
TSet<TObjectPtr<UClass>> PreloadedCues;
TMap<FObjectKey, TSet<FObjectKey>> PreloadedCueReferencers;

UPROPERTY(transient)
TSet<TObjectPtr<UClass>> AlwaysLoadedCues;
```

★ `UPROPERTY(transient)` —— **小写 transient**（源项目原文，与 24 号一致）
★ `PreloadedCueReferencers` **没有 UPROPERTY**（键是 FObjectKey，不参与反射）

### ⑩ 私有嵌套 struct `FLoadedGameplayTagToProcessData`（`.h` 57~64 行）

```cpp
struct FLoadedGameplayTagToProcessData
{
	FGameplayTag Tag;
	TWeakObjectPtr<UObject> WeakOwner;

	FLoadedGameplayTagToProcessData() {}
	FLoadedGameplayTagToProcessData(const FGameplayTag& InTag, const TWeakObjectPtr<UObject>& InWeakOwner) : Tag(InTag), WeakOwner(InWeakOwner) {}
};
```

无 U 前缀、不是 USTRUCT、无 `GENERATED_BODY`；两个构造函数内联在一行。

### ⑪ 三个 `UFortAssetManager_*` 全局常量（`.cpp` 387~389 行）

```cpp
const FPrimaryAssetType UFortAssetManager_GameplayCueRefsType = TEXT("GameplayCueRefs");
const FName UFortAssetManager_GameplayCueRefsName = TEXT("GameplayCueReferences");
const FName UFortAssetManager_LoadStateClient = FName(TEXT("Client"));
```

★ 名字带 **`UFort`** —— 从 Fortnite 沿用，Epic 没改，**照抄**。

### ⑫ 两个构造函数写法（`.cpp` 54~57 / `.h` 26 行）

```cpp
// .h
ULyraGameplayCueManager(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
// .cpp
ULyraGameplayCueManager::ULyraGameplayCueManager(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}
```

★ 默认参数只写在 `.h`；`.cpp` 是 `{` 换行 `}`（对比 15 号的 `{}` 单行）。

### ⑬ `GetRuntimeCueSet()`（`.cpp` 394 行）

父类 `UGameplayCueManager` 提供的成员函数，返回 `UGameplayCueSet*`。

### ⑭ `//@TODO` 保留英文（`.cpp` 77 行）

```cpp
//@TODO: Try to collect these by filtering GameplayCue. tags out of native gameplay tags?
```

★ Epic 遗留待办，**照抄不译**（属于「允许保留英文」三类之一）。

### ⑮ AssetManager 的 Bundle 机制（`.cpp` 400~404 行）

```cpp
FAssetBundleData BundleData;
BundleData.AddBundleAssetsTruncated(UFortAssetManager_LoadStateClient, CuePaths);

FPrimaryAssetId PrimaryAssetId = FPrimaryAssetId(UFortAssetManager_GameplayCueRefsType, UFortAssetManager_GameplayCueRefsName);
UAssetManager::Get().AddDynamicAsset(PrimaryAssetId, FSoftObjectPath(), BundleData);
```

- `FAssetBundleData` = Bundle 数据容器
- `AddBundleAssetsTruncated(State, Paths)` = 把一组软路径塞进某状态的 Bundle（有上限保护）
- `AddDynamicAsset(...)` = 向 AssetManager 注册动态主资产
- 整套是 UE 的 **AssetManager Bundle 机制**：主资产 → Bundle → 软路径

---

## 三、内部结构全景

```text
LyraGameplayCueManager.h（79 行代码 / 115 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "GameplayCueManager.h"（5）
├─ #include "LyraGameplayCueManager.generated.h"（7）★ 必须最后
├─ 五个前置声明（9~13）
├─ 块注释（15~19）★ 已译中文
├─ UCLASS()（20）★ 空括号
├─ class ULyraGameplayCueManager : public UGameplayCueManager（21）
│  ├─ GENERATED_BODY()（23）
│  ├─ 构造函数（26）
│  ├─ Get()（28）
│  ├─ //~UGameplayCueManager interface（30）
│  ├─ 四个 override（31~34）
│  ├─ //~End of ...（35）
│  ├─ DumpGameplayCues（37）
│  ├─ LoadAlwaysLoadedCues（40）
│  ├─ RefreshGameplayCuePrimaryAsset（43）
│  ├─ private: 九个函数（45~54）
│  ├─ private: 嵌套 struct（56~64）
│  └─ private: 成员（66~78）
└─ };（79）

LyraGameplayCueManager.cpp（406 行代码 / 610 行含注释）
├─ 版权注释（1）
├─ 八个 include（3~10）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（12）
├─ ////// 分隔线（14）★ 70 斜杠
├─ enum class ELyraEditorLoadMode（16~28）
├─ namespace LyraGameplayCueManagerCvars（30~38）
│  ├─ FAutoConsoleCommand（32~35）
│  └─ LoadMode（37）
├─ const bool bPreloadEvenInEditor = true;（40）
├─ ////// 分隔线（42）
├─ struct FGameplayCueTagThreadSynchronizeGraphTask（44~50）
├─ ////// 分隔线（52）
├─ 构造函数（54~57）
├─ Get()（59~62）
├─ OnCreated()（64~69）
├─ LoadAlwaysLoadedCues()（71~93）★ 第 76 行 Tab 空行、77 行 //@TODO
├─ ShouldAsyncLoadRuntimeObjectLibraries()（95~114）
├─ ShouldSyncLoadMissingGameplayCues()（116~119）
├─ ShouldAsyncLoadMissingGameplayCues()（121~124）
├─ DumpGameplayCues()（126~178）
├─ OnGameplayTagLoaded()（180~208）
├─ HandlePostGarbageCollect()（210~217）
├─ ProcessLoadedTags()（219~250）
├─ ProcessTagToPreload()（252~289）
├─ OnPreloadCueComplete()（291~300）
├─ RegisterPreloadedCue()（302~319）
├─ HandlePostLoadMap()（321~352）
├─ UpdateDelayLoadDelegateListeners()（354~379）
├─ ShouldDelayLoadGameplayCues()（381~385）
├─ 三个 UFort 常量（387~389）
└─ RefreshGameplayCuePrimaryAsset()（391~405）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `GameplayCueManager.h` | `UGameplayCueManager` 基类 | GameplayAbilities 模块 | ✅ Build.cs 已声明 |
| `Engine/AssetManager.h` | `UAssetManager::Get().AddDynamicAsset` | 引擎 | ✅ |
| `LyraLogChannels.h` | `LogLyra` 通道 | **S00 已建** | ✅ |
| `GameplayCueSet.h` | `UGameplayCueSet` / `FGameplayCueNotifyData` | GameplayAbilities | ✅ |
| `AbilitySystemGlobals.h` | `UAbilitySystemGlobals::Get()` | GameplayAbilities | ✅ |
| `GameplayTagsManager.h` | `UGameplayTagsManager` | GameplayTags | ✅ |
| `UObject/UObjectThreadContext.h` | `FUObjectThreadContext` | CoreUObject | ✅ |
| `Async/Async.h` | `TGraphTask` | Core | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），无 json。
2. ⚠️ **`.cpp` 第 76 行一个 Tab 的空行** —— 别写成纯空行。
3. ⚠️ **`.cpp` 第 77 行 `//@TODO:`** —— 保留英文。
4. ⚠️ **`.cpp` 三条 `//////` 分隔线**（第 14 / 42 / 52 行），各 70 斜杠。
5. ⚠️ **`UPROPERTY(transient)` 小写**（`.h` 68 / 73 行）。
6. ⚠️ **三个 `UFortAssetManager_*` 名字带 Fort** —— 照抄。
7. ⚠️ **第 82 行 `/*ErrorIfNotFound=*/ false`** —— 行内块注释。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发第 3 轮 `System\LyraAssetManager.h` + `.cpp`（171 + 273 行）。

---

## 六、本文件在项目里的位置

```text
现在：一个还没被注册的 Cue 管理器
往后：
├─ 第 3 轮 LyraAssetManager.cpp 会 include 它并调 InitializeGameplayCueManager()
├─ 第 3 轮还有 CueManager 主资产（RefreshGameplayCuePrimaryAsset）
└─ S07 依赖链（01 → 02 → 03 → 04/05/06）：
   01 LyraAssetManagerStartupJob     ✅
   02 LyraGameplayCueManager         ← 本轮
   03 LyraAssetManager               ⬜
   04 LyraGameEngine / 05 LyraGameSession / 06 LyraGameInstance  ⬜
```

---

**下一步**：第 3 轮 `Source\LyraGame\System\LyraAssetManager.h` + `.cpp`（171 + 273 行，S07 的总调度）。