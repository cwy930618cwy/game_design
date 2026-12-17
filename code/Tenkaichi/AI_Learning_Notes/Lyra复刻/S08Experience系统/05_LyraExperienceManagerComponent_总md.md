# 05 — `GameModes\LyraExperienceManagerComponent.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceManagerComponent.h`（**102 行**）+ `.cpp`（**467 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraExperienceManagerComponent.h` + `.cpp`
> **⚠️ S08 第 5 轮 —— S08 最重的一轮**（`.h` 102 + `.cpp` 467 = **569 行**）。
> **⚠️ 全工程首次**：`DECLARE_MULTICAST_DELEGATE_OneParam`、`enum class` 状态机、`final` + 多继承、`DECLARE_MULTICAST` 委托、`DOREPLIFETIME` 网络复制、`[This=this]` 初始化捕获、`#if !UE_SERVER`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**Experience 的「加载总指挥」** —— 挂在 GameState 上，负责把 01 号的 Experience 定义、02 号的 ActionSet、GameFeature 插件和一堆动作**全部加载并激活**，然后按高 / 普通 / 低三档优先级通知所有等待者。

```text
ULyraExperienceManagerComponent（UGameStateComponent + ILoadingProcessInterface）
│
├─ SetCurrentExperience(id)      ← 设当前 Experience → StartExperienceLoad()
│
├─ 加载流程（状态机）：
│    Unloaded → Loading → LoadingGameFeatures → LoadingChaosTestingDelay
│              → ExecutingActions → Loaded → Deactivating → Unloaded
│
├─ StartExperienceLoad()        → 收集 Experience + ActionSet 主资产 → 按 Bundle 异步加载
├─ OnExperienceLoadComplete()   → 收集 GameFeature 插件 URL → 逐个加载激活
├─ OnGameFeaturePluginLoadComplete() → 计数递减 → 归零进下一步
├─ OnExperienceFullLoadCompleted() → 执行动作 → 广播三档委托
│
├─ CallOrRegister_OnExperienceLoaded_HighPriority / 普通 / LowPriority
│    已加载 → 立即 Execute；未加载 → Add 进委托列表
│
└─ EndPlay() → 停用插件 + 停用动作 → OnAllActionsDeactivated() → 复位
```

**加载状态机**：

```text
Unloaded
  → Loading                 ← StartExperienceLoad
  → LoadingGameFeatures     ← 有插件要激活时（否则直接 ExecutingActions）
  → LoadingChaosTestingDelay ← 仅当随机延迟 > 0（测试用）
  → ExecutingActions        ← 执行所有动作
  → Loaded                  ← 广播三档委托
  → Deactivating            ← EndPlay
  → Unloaded                ← OnAllActionsDeactivated
```

---

## 二、十六个要点

### ① `namespace UE::GameFeatures { struct FResult; }`（`.h` 10）★

- 一行写完的「嵌套命名空间 + 前置声明结构体」（C++17 语法）
- 只给第 73 行的形参用（引用，不需完整定义）

### ② `DECLARE_MULTICAST_DELEGATE_OneParam`（`.h` 14）★

```cpp
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLyraExperienceLoaded, const ULyraExperienceDefinition* /*Experience*/);
```

- **全工程第一次多播委托宏**
- 参数名是注释 `/*Experience*/` —— 源项目原文保留
- 用法：`FOnLyraExperienceLoaded::FDelegate` / `Add(MoveTemp(...))` / `Broadcast(...)` / `Clear()`

### ③ `enum class ELyraExperienceLoadState`（`.h` 16~25）★

7 个值：`Unloaded` / `Loading` / `LoadingGameFeatures` / `LoadingChaosTestingDelay` / `ExecutingActions` / `Loaded` / `Deactivating`

- 最后一个 `Deactivating` **无尾逗号**
- 纯 C++ enum class（不是 UENUM）

### ④ `final` + 多继承（`.h` 28）★

```cpp
class ULyraExperienceManagerComponent final : public UGameStateComponent, public ILoadingProcessInterface
```

- `final`：不许再派生
- 多继承：类 `UGameStateComponent` + 接口 `ILoadingProcessInterface`
- `UCLASS()` 空括号（第 27 行）

### ⑤ 三档 `CallOrRegister_OnExperienceLoaded*`（`.h` 50 / 54 / 58；`.cpp` 70~104）

```cpp
if (IsExperienceLoaded()) { Delegate.Execute(CurrentExperience); }
else { OnExperienceLoaded_HighPriority.Add(MoveTemp(Delegate)); }
```

- 三个函数体同款，只换委托成员
- `MoveTemp(Delegate)` 零拷贝搬进委托列表

### ⑥ `SetCurrentExperience`（`.cpp` 56~68）★

```cpp
ULyraAssetManager& AssetManager = ULyraAssetManager::Get();
FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(ExperienceId);
TSubclassOf<ULyraExperienceDefinition> AssetClass = Cast<UClass>(AssetPath.TryLoad());
check(AssetClass);
const ULyraExperienceDefinition* Experience = GetDefault<ULyraExperienceDefinition>(AssetClass);
check(Experience != nullptr);
check(CurrentExperience == nullptr);
CurrentExperience = Experience;
StartExperienceLoad();
```

- `GetDefault<T>(类)` 取 CDO（类默认对象）
- 三个 `check` 连写

### ⑦ `namespace LyraConsoleVariables`（`.cpp` 28~48）

- 2 个 `FAutoConsoleVariableRef` + 1 个函数 `GetExperienceLoadDelayDuration()`
- `FMath::FRand()` 取 0~1 随机数

### ⑧ 网络复制三件套（`.h` 68 / 80；`.cpp` 53 / 373~378）★

| 位置 | 内容 |
|---|---|
| `.h` 80 | `UPROPERTY(ReplicatedUsing=OnRep_CurrentExperience)` —— `=` 两边**无空格** |
| `.h` 68 | `UFUNCTION()` 包着 `void OnRep_CurrentExperience();` |
| `.cpp` 377 | `DOREPLIFETIME(ThisClass, CurrentExperience);` |
| `.cpp` 53 | `SetIsReplicatedByDefault(true);` |

### ⑨ `ChangeBundleStateForPrimaryAssets` / `CreateCombinedHandle`（`.cpp` 169 / 182）

- 按主资产 ID + Bundle 名列表异步加载（高优先级）
- `CreateCombinedHandle({ BundleLoadHandle, RawLoadHandle })` 把两个句柄合成一个
- 第 189 行 `&ThisClass::OnExperienceLoadComplete` —— 用 `ThisClass` 而不是类名

### ⑩ `[This=this]` 初始化捕获 + `AddUnique` + `ensureMsgf`（`.cpp` 226~237）

```cpp
auto CollectGameFeaturePluginURLs = [This=this](const UPrimaryDataAsset* Context, const TArray<FString>& FeaturePluginList)
```

- ★ `[This=this]` —— C++14 初始化捕获（Epic 惯例）
- `AddUnique` 去重；`Reset()` 清空
- ★ 第 231 行 `/*out*/ PluginURL` 保留
- ★ 第 241~249 行是**源项目被注释掉的旧代码**（逐行保留）

### ⑪ 延迟定时器（`.cpp` 302）

```cpp
FTimerHandle DummyHandle;
GetWorld()->GetTimerManager().SetTimer(DummyHandle, this, &ThisClass::OnExperienceFullLoadCompleted, DelaySecs, /*bLooping=*/ false);
```

- 局部 `DummyHandle` 用完即弃
- `/*bLooping=*/` 参数名注释保留

### ⑫ `FGameFeatureActivatingContext` / `FGameFeatureDeactivatingContext`（`.cpp` 311 / 404）

```text
激活顺序：OnGameFeatureRegistering() → OnGameFeatureLoading() → OnGameFeatureActivating(Context)
停用顺序：OnGameFeatureDeactivating(Context) → OnGameFeatureUnregistering()
```

- `SetRequiredWorldContextHandle(ExistingWorldContext->ContextHandle)` 限定世界

### ⑬ 三档广播 + `Clear()`（`.cpp` 345~354）

```cpp
LoadState = ELyraExperienceLoadState::Loaded;
OnExperienceLoaded_HighPriority.Broadcast(CurrentExperience);
OnExperienceLoaded_HighPriority.Clear();
OnExperienceLoaded.Broadcast(CurrentExperience);
OnExperienceLoaded.Clear();
OnExperienceLoaded_LowPriority.Broadcast(CurrentExperience);
OnExperienceLoaded_LowPriority.Clear();
```

顺序：高 → 普通 → 低；每档广播完 `Clear()`。

### ⑭ `#if !UE_SERVER`（`.cpp` 357~359）

```cpp
#if !UE_SERVER
	ULyraSettingsLocal::Get()->OnExperienceLoaded();
#endif
```

- 全工程第一次出现「取反」的服务器宏

### ⑮ `EndPlay` 停用流程（`.cpp` 380~445）

- 遍历插件 URL → `ULyraExperienceManager::RequestToDeactivatePlugin(url)` → `DeactivateGameFeaturePlugin(url)`
- 状态 `Loaded → Deactivating`；`NumExpectedPausers = INDEX_NONE`
- `FGameFeatureDeactivatingContext Context(TEXT(""), [this](FStringView) { this->OnActionDeactivationCompleted(); });`
- `NumExpectedPausers == NumObservedPausers` → `OnAllActionsDeactivated()`

### ⑯ `OnAllActionsDeactivated`（`.cpp` 460~466）

```cpp
LoadState = ELyraExperienceLoadState::Unloaded;
CurrentExperience = nullptr;
//@TODO:	GEngine->ForceGarbageCollection(true);
```

---

## 三、内部结构全景

```text
LyraExperienceManagerComponent.h（102 行 / 含注释 150 行）
├─ #pragma once（3）
├─ #include "Components/GameStateComponent.h"（5）
├─ #include "LoadingProcessInterface.h"（6）← 插件
├─ #include "LyraExperienceManagerComponent.generated.h"（8）
├─ namespace UE::GameFeatures { struct FResult; }（10）★
├─ class ULyraExperienceDefinition;（12）
├─ DECLARE_MULTICAST_DELEGATE_OneParam（14）★
├─ enum class ELyraExperienceLoadState（16~25）★
├─ UCLASS()（27）
├─ class ULyraExperienceManagerComponent final : public UGameStateComponent, public ILoadingProcessInterface（28~102）
│  ├─ GENERATED_BODY()（30）
│  ├─ public:（32）
│  │  ├─ 构造函数（34）
│  │  ├─ EndPlay override（37）
│  │  ├─ ShouldShowLoadingScreen override（41）
│  │  ├─ SetCurrentExperience（45）
│  │  ├─ 三档 CallOrRegister（50 / 54 / 58）
│  │  ├─ GetCurrentExperienceChecked（62）
│  │  └─ IsExperienceLoaded（65）
│  ├─ private:（67）
│  │  ├─ OnRep_CurrentExperience（68~69）
│  │  ├─ 加载流程 4 个函数（71~74）
│  │  └─ 停用 2 个函数（76~77）
│  └─ private:（79）
│     ├─ ReplicatedUsing CurrentExperience（80~81）
│     ├─ LoadState（83）
│     ├─ NumGameFeaturePluginsLoading / GameFeaturePluginURLs（85~86）
│     ├─ NumObservedPausers / NumExpectedPausers（88~89）
│     └─ 三个委托成员（95 / 98 / 101）
└─ };

LyraExperienceManagerComponent.cpp（467 行 / 含注释 720 行）
├─ 13 个 include（3~15）
├─ UE_INLINE_GENERATED_CPP_BY_NAME（17）
├─ 9 行 //@TODO（19~27）★ 源项目原文
├─ namespace LyraConsoleVariables（28~48）
├─ 构造函数（50~54）
├─ SetCurrentExperience（56~68）
├─ 三档 CallOrRegister（70~104）
├─ GetCurrentExperienceChecked（106~111）
├─ IsExperienceLoaded（113~116）
├─ OnRep_CurrentExperience（118~121）
├─ StartExperienceLoad（123~212）
├─ OnExperienceLoadComplete（214~276）
├─ OnGameFeaturePluginLoadComplete（278~287）
├─ OnExperienceFullLoadCompleted（289~360）
├─ OnActionDeactivationCompleted（362~371）
├─ GetLifetimeReplicatedProps（373~378）
├─ EndPlay（380~445）
├─ ShouldShowLoadingScreen（447~458）
└─ OnAllActionsDeactivated（460~466）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `Components/GameStateComponent.h` | `UGameStateComponent` 基类 | 引擎 | ✅ |
| `LoadingProcessInterface.h` | `ILoadingProcessInterface` | CommonLoadingScreen 插件 | ✅ |
| `LyraExperienceDefinition.h` | S08 01 号 | 已建 | ✅ |
| `LyraExperienceActionSet.h` | S08 02 号 | 已建 | ✅ |
| `LyraExperienceManager.h` | S08 04 号 | 已建 | ✅ |
| `System/LyraAssetManager.h` | S07 03 号 | 已建 | ✅ |
| `GameFeaturesSubsystem.h` / `GameFeaturesSubsystemSettings.h` / `GameFeatureAction.h` | GameFeatures 插件 | 引擎插件 | ✅ |
| `Settings/LyraSettingsLocal.h` | `ULyraSettingsLocal` | **S19 设置系统** | ⚠️ **悬空** |
| `LyraLogChannels.h` | `LogLyraExperience` | **S00 的 LyraLogChannels.h 里有没有这个频道？** | ⚠️ 查一下 |

> ⚠️ **两个要注意的点**：
> 1. `Settings/LyraSettingsLocal.h` 目前工程里还没有（S19 才建）→ 本轮 `.cpp` 第 14 行无条件 include → **现在编不过**。
> 2. `LogLyraExperience` 日志频道：需要在 `LyraLogChannels.h/.cpp` 里定义（S00 建过）。若没有，也编不过。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 10 行 `namespace UE::GameFeatures { struct FResult; }` —— 单行写法。
3. ⚠️ `.h` 14 行 `DECLARE_MULTICAST_DELEGATE_OneParam` + `/*Experience*/` 保留。
4. ⚠️ `.h` 16~25 行 7 个枚举值，最后一个 `Deactivating` **无尾逗号**。
5. ⚠️ `.h` 28 行 `final` + 多继承（类 + 接口）。
6. ⚠️ `.h` 67 与 79 行 `private:` **出现两次**。
7. ⚠️ `.cpp` 19~27 行 9 行 `//@TODO`（已译中文）；241~249 行是**被注释掉的旧代码**（逐行保留）。
8. ⚠️ `.cpp` 226 行 `[This=this]`；231 行 `/*out*/`；302 行 `/*bLooping=*/` 都保留。
9. ⚠️ `.cpp` 357~359 行 `#if !UE_SERVER`。
10. 敲完说「下一步」→ 剔注释逐字比对 → 发第 6 轮 `AsyncAction_ExperienceReady.h` + `.cpp`（45 + 95 行）。

---

## 六、本文件在项目里的位置

```text
现在：Experience 系统的「加载总指挥」（挂在 GameState 上）
往后：
├─ 06 AsyncAction_ExperienceReady（等待加载完毕的蓝图异步节点）
├─ 07 LyraWorldSettings（地图上配默认 Experience）
├─ 08 LyraGameState（本组件的主人）
└─ 09 LyraGameMode（开局时调 SetCurrentExperience）
```

---

**下一步**：第 6 轮 `Source\LyraGame\GameModes\AsyncAction_ExperienceReady.h` + `.cpp`（45 + 95 行）。