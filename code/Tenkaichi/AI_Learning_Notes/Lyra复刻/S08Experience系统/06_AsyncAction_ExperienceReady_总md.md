# 06 — `GameModes\AsyncAction_ExperienceReady.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\AsyncAction_ExperienceReady.h`（**45 行**）+ `.cpp`（**95 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\AsyncAction_ExperienceReady.h` + `.cpp`
> **⚠️ S08 第 6 轮**。
> **⚠️ 全工程首次出现**：`UBlueprintAsyncActionBase`（蓝图异步节点基类）、`DECLARE_DYNAMIC_MULTICAST_DELEGATE`、`GENERATED_UCLASS_BODY()`、`BlueprintAssignable`、`BlueprintInternalUseOnly`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**蓝图里的「等 Experience 准备好」按钮** —— 拖进蓝图一执行，就等到 Experience 加载完那一刻，再触发 `OnReady` 事件。

```text
蓝图里：
  WaitForExperienceReady(WorldContext)
        ↓ 返回一个异步节点对象
  ├─ Step1_HandleGameStateSet   ← 世界还没 GameState 时先等 GameState
  ├─ Step2_ListenToExperienceLoading ← 在 GameState 上找 ExperienceManagerComponent
  ├─ Step3_HandleExperienceLoaded ← 等 Experience 加载完的回调
  └─ Step4_BroadcastReady       ← 广播 OnReady，并销毁自己

蓝图节点上有一个「OnReady」事件引脚（白色方块）→ 连出来写你要做的事
```

---

## 二、十二个要点

### ① `UBlueprintAsyncActionBase`（`.h` 21）★

- 全工程第一次继承「蓝图异步节点」基类
- 蓝图执行到该节点时调 `Activate()`（`.h` 30 override）
- 完事调 `SetReadyToDestroy()` 销毁自己

### ② `DECLARE_DYNAMIC_MULTICAST_DELEGATE`（`.h` 14）★

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FExperienceReadyAsyncDelegate);
```

| | 05 号 | 06 号 |
|---|---|---|
| 宏 | `DECLARE_MULTICAST_DELEGATE_OneParam` | **`DECLARE_DYNAMIC_MULTICAST_DELEGATE`** |
| 参数 | 1 个 | **0 个** |
| DYNAMIC | 否 | **是（可反射到蓝图）** |

### ③ `GENERATED_UCLASS_BODY()`（`.h` 23）★ 全工程首次

- 老写法：**自动生成一个 public: 区和构造函数声明**
- 所以 `.cpp` 12 行才有构造函数定义（`.h` 里没手动写）
- 其它文件用 `GENERATED_BODY()` —— **源项目混用，照抄别统一**

### ④ `UFUNCTION(..., meta=(WorldContext = "...", BlueprintInternalUseOnly="true"))`（`.h` 27）

- `BlueprintInternalUseOnly="true"`：**不在蓝图里直接显示**（只给自定义异步节点内部调）
- 注意 meta 里两处空格不一致：`WorldContext = "..."` 有空格、`BlueprintInternalUseOnly="true"` 无空格

### ⑤ `RegisterWithGameInstance(World)`（`.cpp` 25）★

```cpp
Action = NewObject<UAsyncAction_ExperienceReady>();
Action->WorldPtr = World;
Action->RegisterWithGameInstance(World);
```

- 让节点跟 GameInstance 生命周期绑定（GameInstance 销毁时节点跟着销毁）
- 与 `SetReadyToDestroy()`（47 / 93 行）成对

### ⑥ `EGetWorldErrorMode::LogAndReturnNull`（`.cpp` 21）

- 对比 S08 03 号用 `ReturnNull`（静默）；本轮用 `LogAndReturnNull`（打日志）
- `.h` 形参名 `WorldContextObject`，`.cpp` 形参名 `InWorldContextObject` —— 参数名可以不同

### ⑦ 四步流程（`.cpp` 31~94）

```text
Activate()
  ├─ 世界在？ → GameState 有？
  │     ├─ 有 → Step2
  │     └─ 没 → World->GameStateSetEvent.AddUObject(Step1)
  ├─ Step1_HandleGameStateSet → RemoveAll(this) → Step2
  ├─ Step2_ListenToExperienceLoading
  │     ├─ 已加载 → SetTimerForNextTick(Step4)
  │     └─ 未加载 → CallOrRegister_OnExperienceLoaded(Step3)
  ├─ Step3_HandleExperienceLoaded → Step4
  └─ Step4_BroadcastReady → OnReady.Broadcast() → SetReadyToDestroy()
  └─ 世界没了 → SetReadyToDestroy()
```

### ⑧ `SetTimerForNextTick`（`.cpp` 76）

- 下一帧才执行（不是等 N 秒）
- 注释说明：即使「碰巧已加载」也要延迟一帧，防止有人依赖「总会同步立刻」

### ⑨ `GameStateSetEvent`（`.cpp` 41 / 55）

```cpp
World->GameStateSetEvent.AddUObject(this, &ThisClass::Step1_HandleGameStateSet);
...
World->GameStateSetEvent.RemoveAll(this);
```

- 与 S07 06 号的 `SessionSubsystem->OnPreClientTravelEvent` 同款监听 / 解绑

### ⑩ `TWeakObjectPtr<UWorld> WorldPtr`（`.h` 44）

- 弱引用世界，`WorldPtr.Get()` 取值（33 / 53 行）
- 没有 `UPROPERTY`（弱引用不需要反射）

### ⑪ `.cpp` 3 / 7 行 include **带 `GameModes/` 前缀**

```cpp
#include "GameModes/AsyncAction_ExperienceReady.h"
#include "GameModes/LyraExperienceManagerComponent.h"
```

源项目混用两种写法，照抄。

### ⑫ `//@TODO:` 两行（`.cpp` 74~75）已译中文

---

## 三、内部结构全景

```text
AsyncAction_ExperienceReady.h（45 行 / 含注释 68 行）
├─ #pragma once（3）
├─ #include "Kismet/BlueprintAsyncActionBase.h"（5）
├─ #include "AsyncAction_ExperienceReady.generated.h"（7）
├─ 4 个前置声明（9~12）★ FFrame 用不到
├─ DECLARE_DYNAMIC_MULTICAST_DELEGATE（14）★
├─ /** 块注释 */（16~19）★
├─ UCLASS()（20）
├─ class UAsyncAction_ExperienceReady : public UBlueprintAsyncActionBase（21~45）
│  ├─ GENERATED_UCLASS_BODY()（23）★
│  ├─ public:（25）WaitForExperienceReady（27~28）+ Activate（30）
│  ├─ public:（32）OnReady（35~36）
│  └─ private:（38）Step1~4（39~42）+ WorldPtr（44）
└─ };

AsyncAction_ExperienceReady.cpp（95 行 / 含注释 134 行）
├─ #include "GameModes/AsyncAction_ExperienceReady.h"（3）★ 带前缀
├─ #include "Engine/Engine.h"（5）
├─ #include "Engine/World.h"（6）
├─ #include "GameModes/LyraExperienceManagerComponent.h"（7）★
├─ #include "TimerManager.h"（8）
├─ UE_INLINE_GENERATED_CPP_BY_NAME（10）
├─ 构造函数（12~15）
├─ WaitForExperienceReady（17~29）
├─ Activate（31~49）
├─ Step1_HandleGameStateSet（51~59）
├─ Step2_ListenToExperienceLoading（61~82）
├─ Step3_HandleExperienceLoaded（84~87）
└─ Step4_BroadcastReady（89~94）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `Kismet/BlueprintAsyncActionBase.h` | `UBlueprintAsyncActionBase` 基类 | 引擎 | ✅ |
| `Engine/Engine.h` / `Engine/World.h` | `GEngine` / `UWorld` | 引擎 | ✅ |
| `TimerManager.h` | `SetTimerForNextTick` | 引擎 | ✅ |
| `GameModes/LyraExperienceManagerComponent.h` | S08 第 5 轮 | 已建 | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 14 行 `DECLARE_DYNAMIC_MULTICAST_DELEGATE` —— **无参、带 DYNAMIC**。
3. ⚠️ `.h` **23 行 `GENERATED_UCLASS_BODY()`** —— 全工程首次，别写成 `GENERATED_BODY()`。
4. ⚠️ `.h` 27 行 meta 里两处空格不一致，照抄。
5. ⚠️ `.h` 25 / 32 行 `public:` 两次。
6. ⚠️ `.cpp` 3 / 7 行 include **带 `GameModes/` 前缀**。
7. ⚠️ `.cpp` 17 行形参名 `InWorldContextObject` 与 `.h` 不同。
8. ⚠️ `.cpp` 76 行 `SetTimerForNextTick`（不是 `SetTimer`）。
9. 敲完说「下一步」→ 剔注释逐字比对 → 发第 7 轮 `LyraWorldSettings.h` + `.cpp`（43 + 54 行）。

---

## 六、本文件在项目里的位置

```text
现在：蓝图异步节点（等 Experience 加载完 → 广播 OnReady）
往后：
├─ 07 LyraWorldSettings（地图上配默认 Experience）
├─ 08 LyraGameState（ExperienceManagerComponent 的主人）
└─ 09 LyraGameMode（开局时调 SetCurrentExperience）
```

---

**下一步**：第 7 轮 `Source\LyraGame\GameModes\LyraWorldSettings.h` + `.cpp`（43 + 54 行）。