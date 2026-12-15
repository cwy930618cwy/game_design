# 21 — `Interaction\LyraInteractionDurationMessage.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\LyraInteractionDurationMessage.h`（**24 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\LyraInteractionDurationMessage.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**。
>
> ⚠️ **目录已存在**：`Source\LyraGame\Interaction\`。
> ⚠️ **本轮无 `.cpp`** —— 24 行全在头文件里。
> ⚠️ **与 14 号几乎同款**：都是「`UE_DECLARE_GAMEPLAY_TAG_EXTERN` + USTRUCT + 两三个字段」，但有三处不同。
> ⚠️ **第 34 行是 `\t` 加空白的「脏行」** —— 源项目原文，敲的时候必须留一个 Tab。

---

## 一、先看全貌

```text
这个文件解决什么：长按交互的「进度条」需要广播进度

场景：玩家按住 E 交互，需要 2 秒才能开锁
├─ 按下 E         → 开始计时
├─ 每一帧         → 广播「已按 0.3 / 0.6 / 0.9 秒」
│                    ↓
│                   UI 画进度条
└─ 按满 2 秒       → 执行真正的交互

广播什么？
├─ 谁在按        → Instigator（AActor*）
└─ 要按多久      → Duration（float，秒）

★ 这个结构体就是那条消息的载荷
```

**与 14 号的对照**：

| | 14 号 `FLyraAbilitySimpleFailureMessage` | 21 号 `FLyraInteractionDurationMessage` |
|---|---|---|
| 用途 | 技能**失败**回执 | 长按交互**进度** |
| 字段数 | 3 个 | **2 个** |
| 字段类型 | `TObjectPtr<APlayerController>` / `FGameplayTagContainer` / `FText` | `TObjectPtr<AActor>` / **`float`** |
| 标签前缀 | 无 `LYRAGAME_API` | 无 `LYRAGAME_API` |

---

## 二、`LyraInteractionDurationMessage.h`（24 行代码 / 39 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型；TObjectPtr 由它带进
#include "CoreMinimal.h"
// 引入 GameplayTags 的标签容器；本文件其实不用 FGameplayTagContainer，源项目原文保留
#include "GameplayTagContainer.h"
// 引入原生 GameplayTag 宏；UE_DECLARE_GAMEPLAY_TAG_EXTERN 在这里
#include "NativeGameplayTags.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraInteractionDurationMessage.generated.h"

// 声明一个原生标签（长按交互进度消息的频道名）
// ★ 本文件只声明；实际定义在 Interaction/Abilities/LyraGameplayAbility_Interact.cpp 第 19 行
// ★ 没有 LYRAGAME_API 前缀（与 14 号一致，与 10 号相反）
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_INTERACTION_DURATION_MESSAGE);

// 声明为蓝图可见的结构体；没有 Const，消息可写
USTRUCT(BlueprintType)
// 长按交互的进度消息；告诉 UI「现在按了多久」
struct FLyraInteractionDurationMessage
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	// 谁在按；★ 是 AActor 不是 APlayerController（对比 14 号）
	// ★ 本文件没有任何 AActor 的前置声明或 include，靠 CoreMinimal 间接包含
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<AActor> Instigator = nullptr;
	
	// 需要按多久（秒）；★ float 不是 double（与 09 号 Magnitude 相反）
	// ★ 默认值是 0 不是 0.0f —— 源项目原文
	UPROPERTY(BlueprintReadWrite)
	float Duration = 0;
};
```

---

## 本段新元素

### ① 与 14 号的四处对比（逐项）

```text
14 号 FLyraAbilitySimpleFailureMessage  vs  21 号 FLyraInteractionDurationMessage

| 项 | 14 号 | 21 号（本文件） |
|---|---|---|
| 字段数 | 3 | **2** |
| 第 1 字段 | TObjectPtr<APlayerController> PlayerController | TObjectPtr<**AActor**> Instigator |
| 第 2 字段 | FGameplayTagContainer FailureTags | **float** Duration |
| 第 3 字段 | FText UserFacingReason | （无） |
| 有无 public: | 有 | 有 |
| UPROPERTY 说明符 | BlueprintReadWrite（无 Category） | BlueprintReadWrite（无 Category） |
| LYRAGAME_API | 无 | 无 |
| 标签前缀 | 无 | 无 |
| 前置声明 | 零个 | 零个 |

★ 两个文件几乎是「同一个模板套出来的」
★ 唯一结构性差异：字段数与类型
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

为什么 14 号用 APlayerController：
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
├─ float 精度足够（约 7 位有效数字，1.234567 秒误差 < 1 微秒）
├─ 网络复制 4 字节 vs double 8 字节 → 省一半带宽
└─ UI 进度条也不需要更高精度

为什么 09 号用 double：
├─ Magnitude 可能表示伤害数值，范围跨度大（1 ~ 1000000）
├─ 且要参与伤害计算的乘法链，累积误差明显
└─ UE5 LWC（Large World Coordinates）默认用 double 做世界坐标相关运算

★ 默认值写 `= 0` 不是 `= 0.0f`：
  C++ 里 int 字面量 0 会隐式转成 float 0.0f
  源项目原文如此，照抄不改
```

### ④ 第 34 行是「Tab + 空白」的脏行

```cpp
	TObjectPtr<AActor> Instigator = nullptr;
	
	UPROPERTY(BlueprintReadWrite)
	float Duration = 0;
```

```text
★ 第 34 行（Instigator 与第二个 UPROPERTY 之间）只有**一个 Tab**，没有任何其他字符

├─ 不是纯空行（纯空行是 0 个字符）
├─ 是「一个 Tab 然后换行」
├─ 这是 Epic 编辑器里「按了 Tab 但没打字」留下的痕迹
├─ 后果：多数编辑器看不出来（看起来就是空行）
├─ ★ 铁律：源项目特殊空白原样保留
└─ ★ 校验时若写成纯空行，剔注释后逐字比对会出现 1 条差异
   （取决于脚本是否 trim；本项目的校验脚本 trim 后比较，所以不报）

★ 敲的时候：在那一行按一次 Tab 再回车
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

### ⑥ 标签定义在 `LyraGameplayAbility_Interact.cpp:19`（第 19 行声明对应的定义）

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
└─ ⚠️ 那个 .cpp 要到 S16（交互子系统）才建，在那之前任何**引用**本标签的代码会 LNK2001
   （本 .h 只是声明，不受影响）

★ 对比 10 号：那个的标签定义在自己配对的 .cpp 里
  因为 10 号本来就有 .cpp（ToDebugString 实现）
```

### ⑦ 命名风格：没有 `Lyra` 前缀的标签变量（第 19 行）

```text
三种标签命名风格，在本项目里并存：

| 文件 | 标签变量名 | 风格 |
|---|---|---|
| 10 号 LyraNotificationMessage | TAG_Lyra_AddNotification_Message | 驼峰 + Lyra 前缀 |
| 14 号 LyraAbilitySimpleFailureMessage | TAG_ABILITY_SIMPLE_FAILURE_MESSAGE | 全大写下划线 |
| 21 号 本文件 | TAG_INTERACTION_DURATION_MESSAGE | 全大写下划线 |

★ 14/21 同一风格（后写的），10 号是老风格
★ 铁律：各写各的，不许统一
```

### ⑧ 两个字段的默认值写法差异（第 33 / 38 行）

```cpp
TObjectPtr<AActor> Instigator = nullptr;    // ← 显式 = nullptr
float Duration = 0;                          // ← 显式 = 0
```

```text
├─ 两个字段都有显式初始值（不像 17 号的 FailureTags 没写）
├─ TObjectPtr 写 = nullptr：明确表示「还没设置」
├─ float 写 = 0：明确表示「时长为 0」
├─ ★ 对比 14 号：
│   ├─ PlayerController = nullptr（有）
│   ├─ FailureTags（无初始值，容器默认空）
│   └─ UserFacingReason（无初始值，FText 默认空）
└─ 为什么这里两个都写：
    两个都是「标量」类型，写明初始值更清晰
```

### ⑨ 本文件是组⑤ 唯一「回到消息系统」的文件

```text
组⑤ 五个文件的分工：

17 FInteractionOption    ── 数据：一条选项
18 FInteractionQuery     ── 数据：查询参数
19 IInteractableTarget   ── 接口：我能做什么
20 IInteractionInstigator── 接口：我选哪个
21 本文件                 ── ★ 消息：长按进度

前四个都是「同步调用链」的一部分（函数参数 / 返回值）
本文件是唯一走「异步消息系统」的：
    UGameplayMessageSubsystem::Get(this).BroadcastMessage(
        TAG_INTERACTION_DURATION_MESSAGE, Msg);
        ↓
    UI 订阅该标签 → 更新进度条
```

### ⑩ 24 行是 S06 里最短的文件之一

```text
S06 已完成的 21 个文件行数对比：

| 文件 | 行数 |
|---|---|
| 21 号 LyraInteractionDurationMessage.h | **24** ← 最短 |
| 14 号 LyraAbilitySimpleFailureMessage.h | 27 |
| 18 号 InteractionQuery.h | 28 |
| 20 号 IInteractionInstigator.h | 31 |
| ... | ... |
| 17 号 InteractionOption.h | 82 |

★ 为什么这么短：
  它就是一个「两字段消息载荷」，没有方法、没有运算符、没有辅助类
  作用纯粹是「给消息系统一个类型」
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\Interaction\`（已存在） |
| 行数 | 代码 24 行 / 含注释 46 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 9 行 | `#include "GameplayTagContainer.h"` —— **一个标签容器字段都没有，照抄不删** |
| 第 19 行 | `UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_INTERACTION_DURATION_MESSAGE);` —— **无 LYRAGAME_API** |
| 第 22 行 | `USTRUCT(BlueprintType)` —— 没有 Const |
| 第 24 行 | `struct FLyraInteractionDurationMessage` |
| 第 29 行 | `public:` —— 对 struct 冗余，源项目有 |
| 字段数 | **2 个**（对比 14 号 3 个） |
| 第 33 行 | `TObjectPtr<AActor> Instigator = nullptr;` —— **AActor 不是 APlayerController** |
| **第 34 行** | **一个 Tab 的脏行**（不是纯空行） |
| 第 38 行 | `float Duration = 0;` —— **float 不是 double，`= 0` 不是 `= 0.0f`** |
| 前置声明 | **零个** —— 不补 `class AActor;` |
| UPROPERTY | 两处都是 `UPROPERTY(BlueprintReadWrite)`，**无 Category** |
| 第 39 行 | `};` 结构体收尾**带分号** |

---

## 与 14 号并排对照

```text
┌────────────────────────────┬──────────────────────────────────┐
│      14 号（失败回执）        │        21 号（进度消息）           │
├────────────────────────────┼──────────────────────────────────┤
│ 3 个字段                    │ 2 个字段                          │
│ TObjectPtr<APlayerController>│ TObjectPtr<AActor>               │
│ FGameplayTagContainer      │ float                            │
│ FText                      │ （无）                            │
├────────────────────────────┼──────────────────────────────────┤
│ 目标：定向投递给某玩家         │ 目标：广播给 UI 画进度条            │
│ 用 Controller 才能定位屏幕    │ 用 Actor 因为可能是 AI / 载具      │
├────────────────────────────┼──────────────────────────────────┤
│ 标签定义：LyraGameplayAbility.cpp:33 │ 标签定义：LyraGameplayAbility_Interact.cpp:19 │
├────────────────────────────┼──────────────────────────────────┤
│ 都无 LYRAGAME_API            │ 都无 LYRAGAME_API                 │
│ 都零前置声明                 │ 都零前置声明                      │
│ 都 UPROPERTY(BlueprintReadWrite) 无 Category │ 同左         │
└────────────────────────────┴──────────────────────────────────┘
```

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\LyraInteractionDurationMessage.h:1-24`（全 24 行实查）
- 标签定义：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\Abilities\LyraGameplayAbility_Interact.cpp:19`
  `UE_DEFINE_GAMEPLAY_TAG(TAG_INTERACTION_DURATION_MESSAGE, "Ability.Interaction.Duration.Message");`
- `NativeGameplayTags.h`：`GameplayTags\Public\NativeGameplayTags.h`
- `TObjectPtr`：`CoreUObject\Public\UObject\ObjectPtr.h`