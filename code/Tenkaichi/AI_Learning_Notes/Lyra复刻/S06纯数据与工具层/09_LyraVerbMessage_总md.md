# 09 — `Messages\LyraVerbMessage.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessage.h`（**39 行**，无 `.cpp`）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\LyraVerbMessage.h`
> **⚠️ S06 第 9 个文件**，第一个 `Messages\` 目录文件，第一个「消息契约」结构体。
> **⚠️ 本轮要新建 `Messages` 目录。**
> **✅ 本轮可独立编译**：只依赖 `CoreMinimal.h` 与 `GameplayTagContainer.h`，两个都是引擎现成头。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**游戏事件的统一电报表**——不管「谁 对 谁 做了什么（带多少、带什么标签）」，都填在同一张表上，收发双方不用为每种事件各定义一种格式。

```text
如果没有它：
├─ 击杀事件 → FOnKillMessage { Killer, Victim, WeaponTag, Damage }
├─ 治疗事件 → FOnHealMessage { Healer, Patient, HealAmount }
├─ 拾取事件 → FOnPickupMessage { Picker, ItemClass, Count }
└─ 每个事件都要定义结构体 + 一个多播委托 + 一套收发代码

有了它：
└─ 全部塞进 FLyraVerbMessage 一张表：
   ├─ Verb       = 动词标签（Lyra.Verb.Kill / Heal / Pickup）
   ├─ Instigator = 发起者
   ├─ Target     = 承受者
   ├─ InstigatorTags / TargetTags / ContextTags = 三组附加标签
   └─ Magnitude  = 数值（伤害 / 治疗量 / 数量）
```

**七个字段怎么读**：

| 字段 | 类型 | 类比 | 说明 |
|---|---|---|---|
| `Verb` | `FGameplayTag` | 动词 | 「做了什么」，如 `Lyra.Verb.Kill` |
| `Instigator` | `TObjectPtr<UObject>` | 主语 | 「谁做的」，可以是 Actor / Component，最宽 UObject |
| `Target` | `TObjectPtr<UObject>` | 宾语 | 「对谁做的」，同样是 UObject |
| `InstigatorTags` | `FGameplayTagContainer` | 主语的定语 | 「发起者当时有什么状态」，如 `Status.Burning` |
| `TargetTags` | `FGameplayTagContainer` | 宾语的定语 | 「承受者当时有什么状态」 |
| `ContextTags` | `FGameplayTagContainer` | 状语 | 「在什么环境下」，如 `Context.Headshot`、`Context.Critical` |
| `Magnitude` | `double` | 数量 | 「做了多少」，默认 `1.0` |

> 🔑 **一句话记忆**：**Instigator Verb Target (in Context, with Magnitude)** —— 源项目第 10 行的英文注释就是这个句式。

---

## 二、五个设计要点

### ① 为什么用 `UObject` 而不是 `AActor`（第 20 / 23 行）

```cpp
TObjectPtr<UObject> Instigator = nullptr;
TObjectPtr<UObject> Target = nullptr;
```

```text
├─ 用 AActor 的话：只能表达「某个 Actor 对某个 Actor」的伤害
├─ 用 UObject 的话：还能表达
│   ├─ 「某个能力实例（UGameplayAbility）对某个 Actor」
│   ├─ 「某个子系统（ULyraTeamSubsystem）对某个玩家状态」
│   └─ 「某个数据资产（ULyraPawnData）对某个 Actor」
├─ 代价：接收方要自己 Cast
└─ 为什么值得：消息系统是基础设施，宁可宽一点，也别为了类型安全限制上层用法
```

### ② 为什么 `Magnitude` 用 `double` 而不是 `float`（第 35 行）

```cpp
double Magnitude = 1.0;
```

```text
├─ UE5 把大部分「游戏用的浮点数」从 float 迁到了 double
│   （LWC：Large World Coordinates）
├─ 但这里真正的理由更简单：**它是网络复制字段**
│   ├─ float  精度 7 位，累加容易积误差
│   └─ double 精度 15 位，伤害累加 / 治疗溢出都够
├─ 默认 1.0 而不是 0：语义上「发生了一次」，计数类事件天然是 1
└─ 注意字面量写法是 1.0 不是 1.0f —— double 默认字面量就带小数点
```

### ③ 三个 `FGameplayTagContainer` 的分工（第 26 / 29 / 32 行）

```text
┌─ InstigatorTags：发起者视角
│   例：玩家开火时身上有 Status.Burning → 子弹附带燃烧
├─ TargetTags：承受者视角
│   例：被打的人是 Status.Shielded → 伤害减免
└─ ContextTags：事件本身视角
    例：Context.Headshot / Context.Critical / Context.Stealth
       与「谁」「对谁」无关，只描述这次事件的性质
```

```text
为什么不用单个 FGameplayTag：
├─ 一次击杀可能同时是「爆头 + 暴击 + 处决」
└─ 容器能装多个，单个标签装不下
```

### ④ `USTRUCT(BlueprintType)` 但**没有** `Const`（第 11 行）

```cpp
USTRUCT(BlueprintType)
struct FLyraVerbMessage
```

```text
对比第 04/05 号文件的数据资产：
├─ UCLASS(BlueprintType, Const, Meta = ...) ULyraGameData   ← 全局数据，只读
├─ UCLASS(BlueprintType, Const, Meta = ...) ULyraPawnData   ← Pawn 配置，只读
└─ USTRUCT(BlueprintType)                   FLyraVerbMessage ← 消息，可写！
```

```text
├─ 消息是「流水」，每个接收方都要往里填/改
├─ 所以七个字段全是 UPROPERTY(BlueprintReadWrite, ...)
└─ 没有 Const 说明符，也没有 EditDefaultsOnly —— 它不是资产，是运行时临时对象
```

### ⑤ `LYRAGAME_API` 只加在函数上，不加在结构体上（第 38 行）

```cpp
LYRAGAME_API FString ToString() const;
```

```text
对比第 05 号文件：
├─ class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset   ← 宏在类名前面
└─ LYRAGAME_API FString ToString() const;                        ← 宏在函数返回类型前面
```

```text
为什么这里只标注函数：
├─ FLyraVerbMessage 是 USTRUCT，不是 UCLASS
│   USTRUCT 没有 vtable、没有 DLL 边界问题，结构体本身不需要导出
├─ 但 ToString() 的实现放在另一个 .cpp 里
│   ★ 实查：E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageHelpers.cpp:16
│   ★ 本文件没有配对的 LyraVerbMessage.cpp
│   所以必须导出这个符号，别的模块才能链接它
└─ 这是「结构体不导出、只有成员函数导出」的常见写法
```

---

## 三、内部结构全景

```text
LyraVerbMessage.h（39 行代码 / 61 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（6）
├─ #include "GameplayTagContainer.h"（8）
├─ #include "LyraVerbMessage.generated.h"（10）★ 必须最后
├─ 中英文块注释（13~14）
├─ USTRUCT(BlueprintType)（15）
├─ struct FLyraVerbMessage（16）
│  ├─ GENERATED_BODY()（19）
│  ├─ Verb              第 22~23 行  ★ 动词
│  ├─ Instigator        第 25~26 行  ★ 发起者
│  ├─ Target            第 28~29 行  ★ 承受者
│  ├─ InstigatorTags    第 31~32 行  ★ 发起者标签
│  ├─ TargetTags        第 34~35 行  ★ 承受者标签
│  ├─ ContextTags       第 37~38 行  ★ 上下文标签
│  ├─ Magnitude         第 40~41 行  ★ 数值
│  └─ ToString()        第 45 行     ★ 带 LYRAGAME_API
└─ };（46）
```

---

## 四、依赖分析

| 依赖 | 作用 | 源码位置 |
|---|---|---|
| `CoreMinimal.h` | 引擎基础类型（`FString`、`int32`、`double`） | `CoreMinimal.h` |
| `FGameplayTag` | `Verb` 字段的类型 | `GameplayTags\Public\GameplayTagContainer.h` |
| `FGameplayTagContainer` | 三个标签容器字段 | 同上 |
| `TObjectPtr` | `Instigator` / `Target` 的类型 | `CoreUObject\Public\UObject\ObjectPtr.h`（由 CoreMinimal 带进） |

> ✅ **本轮不需要任何前置声明** —— 全部类型都由这两个 include 带齐。
> ✅ **本轮不依赖任何 Lyra 自定义文件** —— 是 `Messages\` 组的干净起点。

---

## 五、怎么教（推进节奏）

1. 本轮只教 `.h` 一个文件（**没有 `.cpp`**）：总 md + 复制文件 md + 1 个 json。
2. ⚠️ 先新建目录 `Source\LyraGame\Messages\`。
3. ⚠️ 第 38 行 `LYRAGAME_API` 在**函数返回类型前面**，不在结构体名前面 —— 与第 05 号文件不同。
4. ⚠️ `Magnitude` 是 `double` 且默认 `1.0`（不是 `1.0f`）—— UE5 LWC 之后的写法。
5. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 10 `Messages\LyraNotificationMessage.h/.cpp`。

---

## 六、本文件在项目里的位置

```text
现在：一个还没人用的结构体
往后：
├─ 11 号 VerbMessageHelpers：把它包成「发消息 / 收消息」的蓝图节点
├─ 12 号 VerbMessageReplication：把它放进 FastArray 做网络复制
├─ 13 号 GameplayMessageProcessor：组件基类，自动订阅某些 Verb
├─ S17 表现层：听到 Lyra.Verb.Kill 播击杀特效
└─ S18 UI：听到 Lyra.Verb.Score 刷新计分板
```

```text
数据流（等 11~13 号建完就能跑通）：

  游戏代码               消息系统                 蓝图/UI
┌──────────┐        ┌──────────────┐        ┌──────────┐
│ 填 7 个字段│──发布──▶│ FLyraVerbMessage│──订阅──▶│ 收到处理  │
└──────────┘        └──────────────┘        └──────────┘
```

---

**下一步**：第 10 个文件 `Source\LyraGame\Messages\LyraNotificationMessage.h` + `.cpp`（40 + 9 行，带原生 GameplayTag 声明）。