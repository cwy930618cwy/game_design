# 21 — `Interaction\LyraInteractionDurationMessage.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\LyraInteractionDurationMessage.h`（**24 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\LyraInteractionDurationMessage.h`
> **⚠️ S06 第 21 个文件**，组⑤ 交互系统接口**收尾**（17~21 共 5 轮全部完成）。
> **⚠️ 24 行 —— S06 里最短的文件**（与 14 号 27 行几乎同款模板）。
> **⚠️ 第 34 行是「一个 Tab + 换行」的脏行** —— 源项目原文，敲时按一次 Tab 再回车。
> ✅ **本轮可独立编译**：只声明标签，不引用定义。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**长按交互的「进度播报」**——告诉 UI「现在按了多久，还要按多久」。

```text
场景：玩家按住 E 开锁，需要 2 秒

├─ 按下 E           → 交互技能开始计时
├─ 每帧广播一条    → FLyraInteractionDurationMessage{ Instigator=玩家, Duration=2.0 }
│                      ↓ 走消息系统（TAG_INTERACTION_DURATION_MESSAGE）
│                    UI 收到 → 画进度条
└─ 按满 2 秒        → 执行真正的交互（开门 / 开箱）

为什么需要「广播」而不是「直接调 UI」：
├─ 交互逻辑在交互技能里（S16 才建）
├─ 进度条在 UI 里（S18 才建）
├─ 两者互不认识，靠消息系统解耦
└─ UI 订阅标签 → 收到就连进度条，没收到就不显示
```

**与 14 号（失败回执）的关系**：

| | 14 号 `FLyraAbilitySimpleFailureMessage` | 21 号 本文件 |
|---|---|---|
| 触发时机 | 技能**放不出来**时 | 长按**正在进行**时（每帧） |
| 字段数 | 3 | **2** |
| 第一字段 | `TObjectPtr<APlayerController>` | `TObjectPtr<AActor>` |
| 第二字段 | `FGameplayTagContainer` | **`float`** |
| 第三字段 | `FText` | （无） |
| 结构模板 | `UE_DECLARE_GAMEPLAY_TAG_EXTERN` + USTRUCT + 字段 | **完全相同** |

---

## 二、十个设计要点

### ① 与 14 号几乎是同一模板（全文件）

```text
两个文件逐项对照：

| 项 | 14 号 | 21 号（本文件） |
|---|---|---|
| 版权行 | ✅ | ✅ |
| #pragma once | ✅ | ✅ |
| #include CoreMinimal.h | ✅ | ✅ |
| #include GameplayTagContainer.h | ✅（要用） | ✅（**不用，照抄**） |
| #include NativeGameplayTags.h | ✅ | ✅ |
| #include *.generated.h（最后） | ✅ | ✅ |
| UE_DECLARE_GAMEPLAY_TAG_EXTERN | ✅ 无 LYRAGAME_API | ✅ 无 LYRAGAME_API |
| USTRUCT(BlueprintType) | ✅ 无 Const | ✅ 无 Const |
| public:（冗余） | ✅ | ✅ |
| UPROPERTY(BlueprintReadWrite) 无 Category | ✅ | ✅ |
| 前置声明 | 零个 | 零个 |
| 字段数 | 3 | **2** |

★ 唯一结构性差异 = 字段数量与类型
★ 这就是「Lyra 消息契约文件」的标准模板
```

### ② `TObjectPtr<AActor>` 而不是 `<APlayerController>`（第 33 行）

```cpp
UPROPERTY(BlueprintReadWrite)
TObjectPtr<AActor> Instigator = nullptr;
```

```text
★ 14 号用 APlayerController（更具体），本文件用 AActor（更泛）

为什么这里用 AActor：
├─ 长按交互的发起者可能是**任何 Actor**
│   ├─ 玩家角色（APawn / ALyraCharacter）
│   ├─ AI 控制的角色
│   └─ 甚至可能是载具
├─ 用 APlayerController 会排除 AI（AI 没有 PlayerController）
└─ 用 AActor 最泛，谁都能发起

为什么 14 号必须用 APlayerController：
├─ 技能失败回执要「定向投递」给某个玩家弹提示
├─ 只有 PlayerController 能定位「哪个玩家的屏幕」
└─ 所以必须具体到 Controller

★ 命名 Instigator（挑唆者 / 发起者）：
  与 FGameplayEventData::Instigator、FLyraVerbMessage::Instigator 同一套命名
```

### ③ `float Duration = 0` 用 float 不用 double（第 38 行）

```cpp
UPROPERTY(BlueprintReadWrite)
float Duration = 0;
```

```text
★ 与 09 号 FLyraVerbMessage::Magnitude（double）相反

为什么这里用 float：
├─ 交互时长是人能感知的量级（0.5 ~ 5 秒）
├─ float 精度足够（约 7 位有效数字）
├─ 网络复制 4 字节 vs double 8 字节 → 省一半带宽
└─ UI 进度条不需要更高精度

为什么 09 号用 double：
├─ Magnitude 可能表示伤害数值，范围跨度大（1 ~ 1000000）
├─ 且要参与伤害计算的乘法链，累积误差明显
└─ UE5 LWC（Large World Coordinates）默认 double

★ 默认值写 `= 0` 不是 `= 0.0f`：
  C++ 里 int 字面量 0 会隐式转成 0.0f；源项目原文如此，照抄不改
```

### ④ 第 34 行是「Tab + 空白」的脏行

```cpp
	TObjectPtr<AActor> Instigator = nullptr;
	                    ← 第 34 行：只有一个 Tab，没有其他字符
	UPROPERTY(BlueprintReadWrite)
	float Duration = 0;
```

```text
├─ 不是纯空行（纯空行 = 0 个字符）
├─ 是「一个 Tab 然后换行」
├─ Epic 编辑器里「按了 Tab 但没打字」留下的痕迹
├─ 后果：多数编辑器看不出来（视觉上就是空行）
├─ ★ 铁律：源项目特殊空白原样保留
└─ ★ 敲的时候：在那一行按一次 Tab 再回车
```

### ⑤ `#include "GameplayTagContainer.h"` 但本文件不用（第 9 行）

```cpp
#include "CoreMinimal.h"
#include "GameplayTagContainer.h"      // ← 本文件两个字段都不是标签类型
#include "NativeGameplayTags.h"
```

```text
├─ 14 号 include 它是因为有 FGameplayTagContainer FailureTags 字段
├─ 21 号**没有**任何标签容器字段，只有 AActor* 与 float
├─ 为什么还 include：
│   ├─ 从 14 号复制过来的惯性
│   └─ NativeGameplayTags.h 内部也需要它（但会自己 include）
├─ 后果：编译稍慢，功能正确
└─ ★ 铁律：源项目细节原样保留，不许「优化掉多余的 include」
```

### ⑥ 标签定义在 `LyraGameplayAbility_Interact.cpp:19`（第 19 行声明的对应定义）

```cpp
// 本文件第 19 行（声明）
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_INTERACTION_DURATION_MESSAGE);

// Interaction/Abilities/LyraGameplayAbility_Interact.cpp 第 19 行（定义）
UE_DEFINE_GAMEPLAY_TAG(TAG_INTERACTION_DURATION_MESSAGE, "Ability.Interaction.Duration.Message");
```

```text
★ 与 14 号完全同款模式：「谁广播谁定义」

├─ 声明在本文件（数据契约所在）
├─ 定义在真正发消息的那个 .cpp 里
├─ 标签路径：Ability.Interaction.Duration.Message
├─ 本文件没有 .cpp —— 因为结构体不需要实现
└─ ⚠️ 那个 .cpp 要到 S16（交互子系统）才建
   在那之前任何**引用**本标签的代码会 LNK2001（本 .h 只声明，不受影响）

★ 对比 10 号：那个的标签定义在自己配对的 .cpp 里
  因为 10 号本来就有 .cpp（ToDebugString 实现）
```

### ⑦ 三种标签命名风格在本项目并存（第 19 行）

```text
| 文件 | 标签变量名 | 风格 | 年代 |
|---|---|---|---|
| 10 号 LyraNotificationMessage | TAG_Lyra_AddNotification_Message | 驼峰 + Lyra | 老 |
| 14 号 LyraAbilitySimpleFailureMessage | TAG_ABILITY_SIMPLE_FAILURE_MESSAGE | 全大写下划线 | 新 |
| 21 号 本文件 | TAG_INTERACTION_DURATION_MESSAGE | 全大写下划线 | 新 |

★ 14/21 同一风格（后写的），10 号是老风格
★ 铁律：各写各的，不许「统一」
```

### ⑧ 两个字段都写了显式初始值（第 33 / 38 行）

```cpp
TObjectPtr<AActor> Instigator = nullptr;    // ← 显式 = nullptr
float Duration = 0;                          // ← 显式 = 0
```

```text
├─ 两个字段都有初始值（不像 14 号的 FailureTags / UserFacingReason 没写）
├─ 为什么这里都写：
│   ├─ 两个都是「标量」类型，写明更清晰
│   └─ 都表示「消息刚构造出来时的中性状态」
└─ ★ 对比 14 号三字段：
    ├─ PlayerController = nullptr（有）
    ├─ FailureTags（无，容器默认空）
    └─ UserFacingReason（无，FText 默认空）
```

### ⑨ 组⑤ 唯一「走异步消息系统」的文件

```text
组⑤ 五个文件的分工：

17 FInteractionOption    ── 数据：一条选项（同步参数）
18 FInteractionQuery     ── 数据：查询参数（同步参数）
19 IInteractableTarget   ── 接口：我能做什么（同步调用）
20 IInteractionInstigator── 接口：我选哪个（同步调用）
21 本文件                 ── ★ 消息：长按进度（异步广播）

前四个都是「同步调用链」的一部分
本文件是唯一走消息系统的：
    UGameplayMessageSubsystem::Get(this).BroadcastMessage(
        TAG_INTERACTION_DURATION_MESSAGE, Msg);
        ↓ 异步
    UI 订阅该标签 → 更新进度条
```

### ⑩ 24 行 —— S06 最短

```text
S06 前 21 个文件行数对比（节选）：

| 文件 | 行数 |
|---|---|
| **21 号 LyraInteractionDurationMessage.h** | **24** ← 最短 |
| 14 号 LyraAbilitySimpleFailureMessage.h | 27 |
| 18 号 InteractionQuery.h | 28 |
| 20 号 IInteractionInstigator.h | 31 |
| 15 号 LyraAbilitySourceInterface.h | 36 |
| 16 号 LyraTaggedActor.h | 36 |
| 17 号 InteractionOption.h | 82 |

★ 为什么这么短：
  它就是一个「两字段消息载荷」，没有方法、没有运算符、没有辅助类
  作用纯粹是「给消息系统一个类型」+「给标签一个声明」
```

---

## 三、内部结构全景

```text
LyraInteractionDurationMessage.h（24 行代码 / 39 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（7）
├─ #include "GameplayTagContainer.h"（9）★ 不用但照抄
├─ #include "NativeGameplayTags.h"（11）
├─ #include "LyraInteractionDurationMessage.generated.h"（14）★ 必须最后
├─ UE_DECLARE_GAMEPLAY_TAG_EXTERN（19）★ 无 LYRAGAME_API
├─ USTRUCT(BlueprintType)（22）
├─ struct FLyraInteractionDurationMessage（24）
│  ├─ GENERATED_BODY()（27）
│  ├─ public:（29）
│  ├─ UPROPERTY（32）
│  ├─ Instigator（33）
│  ├─ 【Tab 脏行】（34）★ 源项目原文
│  ├─ UPROPERTY（37）
│  └─ Duration（38）
└─ };（39）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | `TObjectPtr`、`AActor` 声明 | 引擎 | ✅ |
| `GameplayTagContainer.h` | **本文件一个类型都不用** | 引擎 GameplayTags | ✅ 照抄保留 |
| `NativeGameplayTags.h` | `UE_DECLARE_GAMEPLAY_TAG_EXTERN` | 引擎 GameplayTags | ✅ |
| `TAG_INTERACTION_DURATION_MESSAGE` 的定义 | 标签本体 | `LyraGameplayAbility_Interact.cpp:19`（**S16 才建**） | ⚠️ 本 .h 只声明不受影响 |

> ✅ **本轮 `.h` 单独可编译**（只声明标签，不定义）。
> ⚠️ 引用该标签的代码要到 S16 才能编过。

---

## 五、怎么教（推进节奏）

1. 本轮只教 `.h` 一个文件（**没有 `.cpp`**）：总 md + 复制文件 md + 1 个 json。
2. ⚠️ **24 行是本阶段最短** —— 但不要因为短就敷衍，模板细节要讲透。
3. ⚠️ **第 34 行的 Tab 脏行** —— 敲的时候按一次 Tab 再回车。
4. ⚠️ **`Instigator` 是 `AActor` 不是 `APlayerController`** —— 与 14 号对比讲。
5. ⚠️ **`Duration` 是 `float` 不是 `double`** —— 与 09 号 Magnitude 对比讲。
6. ⚠️ **第 9 行 include 无用但保留**。
7. ⚠️ **标签定义在 `LyraGameplayAbility_Interact.cpp:19`**（S16 才建）。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才进入组⑥ 零散类型（22 号 `Teams\LyraTeamAgentInterface.h/.cpp`）。

---

## 六、本文件在项目里的位置

```text
现在：一条没人发的进度消息
往后：
├─ S16 交互子系统：ULyraGameplayAbility_Interact 每帧广播它
├─ S18 UI：UInteractionDurationWidget 订阅标签刷新进度条
└─ 消息系统闭环（与 09~13 号同一条总线）：
    发送：BroadcastMessage(TAG_INTERACTION_DURATION_MESSAGE, Msg)
    接收：RegisterListener<FLyraInteractionDurationMessage>(TAG_INTERACTION_DURATION_MESSAGE, ...)

组⑤ 交互系统接口（5 轮全部完成）：
  17 FInteractionOption（答：能做什么）        ✅
   ↓
  18 FInteractionQuery（问：谁在问）            ✅
   ↓
  19 IInteractableTarget（我是可交互物）        ✅
   ↓
  20 IInteractionInstigator（我能决定交互哪个） ✅
   ↓
  21 FLyraInteractionDurationMessage（进度消息）← 本轮 ✅
```

---

**下一步**：进入组⑥ 零散类型定义，第 22 轮 `Source\LyraGame\Teams\LyraTeamAgentInterface.h` + `.cpp`（46 + 28 行，带 `.cpp` 的接口，含 `ConditionalBroadcastTeamChanged` 实现）。