# 13 — `Messages\GameplayMessageProcessor.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\GameplayMessageProcessor.h`（**43 行**）+ `.cpp`（**57 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\GameplayMessageProcessor.h` + `.cpp`
> **⚠️ S06 第 13 个文件**，第一个 `UActorComponent` 子类，**`Messages\` 组收尾**。
> **⚠️ `.h` 第 16 行是命名空间内的枚举前置声明** `namespace EEndPlayReason { enum Type : int; }` —— 全工程第一次出现。
> ✅ **本轮可独立编译**：`GameplayMessageRuntime` 已在 `Build.cs:129`。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**「消息监听器」的通用底座**——派生类只需重写 `StartListening()` 注册订阅，剩下的「组件销毁时自动退订」全由基类包办。

```text
如果没有它，每个监听器都要自己写：
├─ BeginPlay 里订阅（还要判重复订阅）
├─ EndPlay 里退订（忘了就崩：消息来时组件已销毁）
└─ 组件被移除 / 关卡切换 / 游戏结束 三种情况都要覆盖

有了它：
├─ 派生类只写：
│   void UMyProcessor::StartListening() override {
│       AddListenerHandle(MessageSystem.RegisterListener<FMyMsg>(TAG, this, &ThisClass::OnMsg));
│   }
├─ EndPlay 的自动退订由基类包办
└─ 连 StartListening / StopListening 这两个虚函数都是现成的钩子
```

**设计要点（源项目第 17~21 行注释）**：

```text
Base class for any message processor which observes other gameplay messages
and potentially re-emits updates (e.g., when a chain or combo is detected)

Note that these processors are spawned on the server once (not per player)
and should do their own internal filtering if only relevant for some players.
```

> 翻译：**这些处理器在服务端只生成一次（不是每个玩家一个）**，若只与某些玩家相关，需自己内部过滤。

典型派生类（后续阶段）：
- `UAssistProcessor` —— 检测助攻（谁伤害过但没击杀）
- `UEliminationFeedRelay` —— 把击杀消息转成播报通知
- `UComboProcessor` —— 检测连击

---

## 二、七个设计要点

### ① `namespace EEndPlayReason { enum Type : int; }`（第 16 行）

```cpp
namespace EEndPlayReason { enum Type : int; }
```

```text
★ 全工程第一次出现这种写法

├─ EEndPlayReason 不是一个普通枚举，而是：
│   namespace EEndPlayReason
│   {
│       enum Type : int { Destroyed, LevelTransition, EndPlayInEditor, RemovedFromWorld, Quit };
│   }
│   即「命名空间里套一个 enum Type」（避免枚举名污染全局）
├─ 所以前置声明也必须拆成两层：
│   ├─ 声明命名空间 EEndPlayReason
│   └─ 在里面声明 enum Type
├─ 为什么需要前置声明而不是 include：
│   第 43 行只用它当形参类型（const EEndPlayReason::Type EndPlayReason）
│   按值传递但只需要类型名，不需枚举值 → 前置声明够
├─ 为什么不能写 class EEndPlayReason; 或 enum EEndPlayReason;：
│   它是命名空间 + 内部枚举，两层结构必须如实写出
└─ 定义在哪里：Engine/EngineTypes.h
```

### ② `UCLASS(BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))`（第 31 行）

```cpp
UCLASS(BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))
```

```text
★ 三个说明符，与前面所有 UCLASS 都不同：

├─ BlueprintType
│   能被蓝图当变量类型用（与 04/05/09/10/12 号相同）
├─ Blueprintable
│   ★ 全新：允许蓝图继承本类，做出 BP_MyProcessor
│   前面所有类都没有它（数据资产 / 函数库 / USTRUCT 都不需要被继承）
├─ meta=(BlueprintSpawnableComponent)
│   ★ 全新：让本组件出现在「Add Component」下拉列表里
│   没有它 → 蓝图里加不了这个组件，只能 C++ 里 CreateDefaultSubobject
└─ 三者组合 = 「可被蓝图继承、可在蓝图中添加的组件」
```

### ③ `virtual void BeginPlay() override;` / `EndPlay(...)`（第 41 / 43 行）

```cpp
//~UActorComponent 接口开始
virtual void BeginPlay() override;
virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
//~UActorComponent 接口结束
```

```text
├─ 两个都是 UActorComponent 的生命周期钩子，用 override 重写
├─ BeginPlay：组件开始运行时调一次
│   └─ cpp 第 21 行调 StartListening()（空实现，交给派生类）
├─ EndPlay：组件停止时调一次
│   └─ cpp 第 31 行调 StopListening()，第 35~43 行统一退订所有监听
├─ `//~UActorComponent 接口开始/结束` 是章节标记（与 12 号的 FastArray 接口契约同款习惯）
└─ ★ 注意 EndPlay 的形参是 EEndPlayReason::Type（不是 EEndPlayReason 本身）
```

### ④ `virtual void StartListening();` / `StopListening();`（第 47 / 49 行）

```cpp
virtual void StartListening();
virtual void StopListening();
```

```text
★ 这两个是本文件的核心设计：给派生类的两个空钩子

├─ 都是 virtual 但**没有** = 0（不是纯虚）
│   → 派生类可以不重写，用基类的空实现（cpp 第 47~55 行）
├─ 为什么不用纯虚：
│   Lyra 想让纯 C++ 处理器能直接实例化做测试，不强迫必须重写
├─ 谁调用：
│   cpp 第 21 行 BeginPlay 调 StartListening
│   cpp 第 31 行 EndPlay 调 StopListening
└─ 派生类怎么写：
    void UMyProcessor::StartListening()
    {
        AddListenerHandle(MessageSystem.RegisterListener<FMyMsg>(TAG, this, &ThisClass::OnMsg));
    }
```

### ⑤ `protected:` 的 `AddListenerHandle`（第 51~56 行）

```cpp
protected:
	void AddListenerHandle(FGameplayMessageListenerHandle&& Handle);
	double GetServerTime() const;
```

```text
├─ AddListenerHandle：派生类注册监听时调，把句柄存进基类的数组
│   ★ 形参是右值引用 &&，配合 MoveTemp 零拷贝转移
├─ GetServerTime：派生类需要时间戳时调（如判断「3 秒内连杀」）
│   ★ cpp 第 65~78 行：从 GameState 取服务器世界时间，取不到返回 0.0
└─ 为什么是 protected 而不是 private：
    派生类要用，外部不该用
```

### ⑥ `TArray<FGameplayMessageListenerHandle> ListenerHandles;`（第 60 行）

```cpp
private:
	TArray<FGameplayMessageListenerHandle> ListenerHandles;
```

```text
├─ 存所有注册的监听句柄
├─ 为什么必须是成员：EndPlay 时要逐个退订（cpp 第 37~41 行）
├─ FGameplayMessageListenerHandle 来自 GameplayMessageRuntime 插件
│   它是「订阅凭据」，UnregisterListener 需要它
└─ ★ 注意没有 UPROPERTY()：
    这个句柄不是 UObject，不需要反射/GC；加了反而编译报错
```

### ⑦ `MoveTemp(Handle)`（cpp 第 61 行）

```cpp
ListenerHandles.Add(MoveTemp(Handle));
```

```text
├─ MoveTemp = std::move 的 UE 版
├─ 形参是 FGameplayMessageListenerHandle&& Handle（右值引用）
│   → 调用方传临时对象时，直接转移内部资源
├─ 为什么用 Add 而不是 Emplace：
│   MoveTemp 已经避免了拷贝，Add 足够
└─ 对比 07 号 FindComponentsByClass：那里用 return MoveTemp(Components) 返回
```

---

## 三、内部结构全景

```text
GameplayMessageProcessor.h（43 行代码 / 60 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "Components/ActorComponent.h"（7）
├─ #include "GameFramework/GameplayMessageSubsystem.h"（9）★ S01 插件
├─ #include "GameplayMessageProcessor.generated.h"（12）★ 必须最后
├─ namespace EEndPlayReason { enum Type : int; }（16）★ 全工程首次
├─ class UObject;（19）
├─ 类说明块注释（21~29）
├─ UCLASS(BlueprintType, Blueprintable, meta=...)（31）
├─ class LYRAGAME_API UGameplayMessageProcessor : public UActorComponent（33）
│  ├─ GENERATED_BODY()（36）
│  ├─ public:（38）
│  ├─ //~UActorComponent 接口开始（39）
│  ├─ BeginPlay（41）
│  ├─ EndPlay（43）
│  ├─ //~UActorComponent 接口结束（44）
│  ├─ StartListening（47）
│  ├─ StopListening（49）
│  ├─ protected:（51）
│  ├─ AddListenerHandle（54）
│  ├─ GetServerTime（56）
│  ├─ private:（58）
│  └─ ListenerHandles（60）
└─ };（61）

GameplayMessageProcessor.cpp（57 行代码 / 78 行含注释）
├─ 版权注释（1）
├─ #include 自己（4）
├─ #include "Engine/World.h"（7）
├─ #include "GameFramework/GameStateBase.h"（9）
├─ #include UE_INLINE_GENERATED_CPP_BY_NAME（12）
├─ BeginPlay 实现（15~22）
│  └─ StartListening()（21）
├─ EndPlay 实现（25~44）
│  ├─ StopListening()（31）
│  ├─ for 遍历退订（37~41）
│  └─ ListenerHandles.Empty()（43）
├─ StartListening 空实现（47~50）
├─ StopListening 空实现（53~55）
├─ AddListenerHandle 实现（58~62）
└─ GetServerTime 实现（65~78）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `UActorComponent` | 组件基类 | 引擎 | ✅ |
| `UGameplayMessageSubsystem` | 消息总线（`.h` 与 `.cpp` 都要） | **S01 插件** | ✅ |
| `FGameplayMessageListenerHandle` | 订阅句柄 | **S01 插件** | ✅ |
| `EEndPlayReason::Type` | EndPlay 形参 | `Engine/EngineTypes.h` | ✅ |
| `AGameStateBase` | 取服务器时间 | `GameFramework/GameStateBase.h` | ✅ |
| `MoveTemp` | 零拷贝转移 | `Templates/UnrealTemplate.h` | ✅ |

> ✅ **本轮零悬空依赖** —— 全部来自引擎与已建的 S01 插件。
> ⚠️ **本轮建完 `Messages\` 组 5 轮全部完成**（09/10/11/12/13）。

---

## 五、怎么教（推进节奏）

1. 本轮教 `.h` + `.cpp`：总 md + 复制文件 md + 2 个 json。
2. ⚠️ **`.h` 第 16 行是命名空间+枚举的前置声明**，写法独特：`namespace EEndPlayReason { enum Type : int; }` —— 不能简写成 `class EEndPlayReason;`。
3. ⚠️ **`.h` 第 31 行 `Blueprintable` + `BlueprintSpawnableComponent`** —— 前面所有 UCLASS 都没有这两个。
4. ⚠️ **`.cpp` 第 49 行 StartListening 里有一个空行**（`{` 之后空一行再 `}`），源项目原文。
5. ⚠️ **`.h` 第 60 行 `ListenerHandles` 没有 UPROPERTY()** —— 它不是 UObject，加了会编译报错。
6. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 14 `AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h`。

---

## 六、本文件在项目里的位置

```text
现在：一个没有派生类的空底座
往后：
├─ S10 GAS：UAssistProcessor / UEliminationFeedRelay 等派生类挂在 GameState 上
├─ S17 表现层：派生类监听 Lyra.Verb.Kill 播击杀特效
└─ Messages 组完整闭环（09 → 10 → 11 → 12 → 13）：

  09 数据契约
   ↓
  11 转换工具 ────┐
   ↓              │
  12 网络复制 ─────┤
   ↓              │
  13 监听底座 ◀────┘
```

---

**下一步**：第 14 轮 `Source\LyraGame\AbilitySystem\Abilities\LyraAbilitySimpleFailureMessage.h`（27 行，纯数据契约，无 `.cpp`）。