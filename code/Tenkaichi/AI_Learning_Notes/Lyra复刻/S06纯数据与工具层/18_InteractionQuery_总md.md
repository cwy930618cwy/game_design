# 18 — `Interaction\InteractionQuery.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\InteractionQuery.h`（**28 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\InteractionQuery.h`
> **⚠️ S06 第 18 个文件**，组⑤ 交互系统接口第 2 轮。
> **⚠️ 全工程第一次出现 `TWeakObjectPtr`** —— 与前面所有 `TObjectPtr` 语义完全相反。
> ✅ **本轮可独立编译**：目录上轮已建，无新增依赖。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**交互的「问询单」**——发起交互时填好，交给可交互物「你好，我想知道你能做什么」。

```text
玩家走到箱子前，交互系统要问箱子：「你能交互吗？能做什么？」

问的时候得说清楚三件事：
├─ 谁在问          → RequestingAvatar（发起者的 Pawn）
├─ 谁在操作        → RequestingController（控制器，可能不等于 Pawn 的 Owner）
└─ 附加信息        → OptionalObjectData（泛型插槽，各交互自己用）

箱子答完就是 17 号的 FInteractionOption 列表：
┌─────────────┐   Query（问）    ┌──────────────┐
│ 玩家 / 交互系统│ ───────────────> │   可交互物    │
└─────────────┘                  └──────────────┘
       ↑                                 │
       │        Options（答）             │
       └─────────────────────────────────┘
              TArray<FInteractionOption>
```

**与 17 号的镜像关系**：

| | 17 号 `FInteractionOption` | 18 号 `FInteractionQuery` |
|---|---|---|
| 方向 | **答**（能做什么） | **问**（谁在问） |
| 数据 | 目标 + 文字 + 技能 + 控件 | 发起者 + 控制器 + 附加数据 |
| 引用方式 | 强引用居多（`TSubclassOf` / `TObjectPtr`） | **三个全是弱引用** |
| 用在哪 | 返回值（`TArray<FInteractionOption>& OutOptions`） | 入参（`const FInteractionQuery& Query`） |

---

## 二、九个设计要点

### ① `TWeakObjectPtr` —— 弱引用（第 19 / 23 / 27 行，本轮核心）

```cpp
TWeakObjectPtr<AActor> RequestingAvatar;
TWeakObjectPtr<AController> RequestingController;
TWeakObjectPtr<UObject> OptionalObjectData;
```

```text
★ 全工程首次出现，与 TObjectPtr 语义完全相反

| | TObjectPtr<T> | TWeakObjectPtr<T> |
|---|---|---|
| GC 追踪 | ✅ 强引用，对象不会被回收 | ❌ 弱引用，随时可能被回收 |
| 访问 | 直接 -> 与 * | 必须先 .Get() 判空 |
| 典型用途 | 成员变量、长期持有 | 临时参数、观察者、缓存 |
| 17 号 | TargetAbilitySystem（第 73 行） | — |
| 18 号 | — | 全部三个字段 |

为什么查询参数必须用弱引用：
├─ 查询是一帧内用完即弃的临时数据
├─ 存强引用 → 每次查询都给 Avatar / Controller 加一次引用
├─ 用完忘了清 → 对象永远不回收 → 内存泄漏
└─ 更糟：对象本该销毁却因被查询持有而活着 → 逻辑错乱

正确用法：
    Query.RequestingAvatar = MyPawn;        // 赋值直接给裸指针
    if (AActor* Avatar = Query.RequestingAvatar.Get())   // 取用必须判空
    {
        FVector Loc = Avatar->GetActorLocation();
    }

两个高频错误：
├─ Query.RequestingAvatar->GetActorLocation()   → 编译报错，弱指针没有 operator->
└─ 忘判空直接解引用 .Get() 结果                → 对象已回收时崩溃
```

### ② 全文件零前置声明（第 9 行是空行，第 10 行直接块注释）

```text
├─ 前 17 个文件里几乎都写了 class Xxx; 前置声明，18 号一个都没有
│   （唯一例外是 14 号也是零前置声明）
├─ `AActor` / `AController` / `UObject` 全靠间接包含：
│   ├─ CoreMinimal.h → 引擎基础链
│   └─ GameplayAbility.h → 又带进一大批
├─ 依赖「能编过但脆弱」：改 include 顺序可能就断
└─ ★ 铁律：照抄不补
```

### ③ 第 6 行 include 了 `GameplayAbility.h` 却一个类型都不用

```cpp
#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"      // ← 本文件零技能类型
#include "InteractionQuery.generated.h"
```

```text
├─ 三个字段类型是 AActor / AController / UObject，全都来自 CoreMinimal
├─ GameplayAbility.h 带来的 UGameplayAbility / UAbilitySystemComponent /
│   FGameplayAbilitySpecHandle —— 本文件一个都不引用
├─ 为什么还留着：从 17 号复制过来的惯性写法
├─ 后果：编译稍慢，功能正确
└─ ★ 铁律：不许「优化掉多余的 include」
```

### ④ 第 8、9 行是连续两个空行

```cpp
#include "InteractionQuery.generated.h"      // 第 8 行
                                             // 第 9 行（空）
/**  */                                      // 第 10 行
```

```text
★ 源项目第 8、9 两行都是空的 —— 连续两个空行

├─ 前面 17 个文件都是单空行分隔
├─ 这多半是 Epic 删代码时留下的痕迹
├─ 铁律：源项目细节原样保留（含特殊空白）
└─ ★ 敲的时候别只留一个空行
```

### ⑤ `/**  */` 又是空块注释（第 10 行）

```cpp
/**  */
USTRUCT(BlueprintType)
struct FInteractionQuery
```

```text
├─ 星号之间只有两个空格
├─ 与 17 号第 18 行完全一样 —— Epic 在这个目录里习惯性留空
├─ 铁律：不补内容、不删这行
└─ 对比本文件第 17 / 21 / 25 行：那三条**有内容**且已译中文
```

### ⑥ 三处 `UPROPERTY(BlueprintReadWrite)` 全无 `EditAnywhere`

```text
| 行 | 说明符 | 为什么 |
|---|---|---|
| 18 / 22 / 26 | BlueprintReadWrite（仅此一个） | 三个字段全由 C++ 运行时填，编辑器不该手填 |

★ 对比 17 号：那里有 EditAnywhere / BlueprintReadOnly 的多种组合
★ 一个 Category 都没有（与 17 号一致，与 16 号的 Category=Actor 不同）

为什么不给 EditAnywhere：
  查询参数是代码构造的，不存在「策划在编辑器里预配一个查询」的场景
```

### ⑦ `RequestingController` 为什么不等于 Avatar 的 Owner（第 21~23 行）

```text
源项目注释专门强调：「它不必与发起 Avatar 的拥有者相同」

三种业务场景：

├─ 场景 1：正常
│   Controller == Avatar->GetController() —— 两者一致
├─ 场景 2：远程操控
│   玩家 A 的 Controller 操控玩家 B 的 Pawn
│   → RequestingAvatar = B 的 Pawn，RequestingController = A 的 Controller
└─ 场景 3：观战
    旁观者的 Controller + 被观察者的 Pawn

★ 所以两个字段必须分开存，不能只存 Avatar 再 GetController()
★ 这正是「为什么需要 Query 结构」的理由：
  光凭 Avatar 一个指针，拿不到「谁在操作」的完整信息
```

### ⑧ `OptionalObjectData` 是 UObject 泛型插槽（第 25~27 行）

```text
├─ 类型是 UObject 基类 → 泛型插槽，各交互自己 Cast
├─ 典型用法：
│   if (UMyInteractionPayload* Payload =
│           Cast<UMyInteractionPayload>(Query.OptionalObjectData.Get()))
│   {
│       // 用 Payload
│   }
├─ 实际用途举例：
│   ├─ 塞「交互上下文」对象（记录按下了哪个键、从哪个方向来）
│   ├─ 塞一张数据表（决定这次交互生成哪些选项）
│   └─ 塞一个 Payload 结构（携带参数）
├─ ★ 为什么也用弱引用：插槽里的对象随时可能销毁，交互系统不该阻止 GC
└─ ★ 源项目注释里 shove in 是口语「硬塞进去」
```

### ⑨ 三条英文注释已译中文（第 17 / 21 / 25 行）

```cpp
// 源项目原文
/** The requesting pawn. */
/** Allow us to specify a controller - does not need to match the owner of the requesting avatar. */
/** A generic UObject to shove in extra data required for the interaction */

// 本讲义译法
/** 发起请求的 Pawn。 */
/** 允许单独指定一个控制器 —— 它不必与发起 Avatar 的拥有者相同。 */
/** 一个通用 UObject 插槽，用来塞入交互所需的额外数据 */
```

```text
├─ 三条都是**单行**块注释（`/** ... */` 写在一行）
├─ `/**` 与 `*/` 保留，仅正文译中文
└─ 第 10 行的 `/**  */` 是**空的**，不补内容
```

---

## 三、内部结构全景

```text
InteractionQuery.h（28 行代码 / 46 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（7）
├─ #include "Abilities/GameplayAbility.h"（10）★ 一个类型都不用，照抄
├─ #include "InteractionQuery.generated.h"（12）★ 必须最后
├─ （13~14 行连续两个空行）
├─ /**  */（15）★ 空块注释
├─ USTRUCT(BlueprintType)（18）
├─ struct FInteractionQuery（21）
│  ├─ GENERATED_BODY()（24）
│  ├─ public:（26）
│  ├─ /** 发起请求的 Pawn。 */（27）
│  ├─ UPROPERTY（32）
│  ├─ RequestingAvatar（33）
│  ├─ /** 允许单独指定一个控制器… */（35）
│  ├─ UPROPERTY（38）
│  ├─ RequestingController（39）
│  ├─ /** 一个通用 UObject 插槽… */（41）
│  ├─ UPROPERTY（44）
│  └─ OptionalObjectData（45）
└─ };（46）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | `TWeakObjectPtr`、`AActor`/`AController`/`UObject` 声明 | 引擎 | ✅ |
| `Abilities/GameplayAbility.h` | **本文件一个类型都不用** | 引擎 GameplayAbilities | ✅ 照抄保留 |
| `TWeakObjectPtr` | 三个字段的类型 | `UObject/WeakObjectPtr.h`（经 CoreMinimal） | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。
> ⚠️ 无任何前置声明 —— 靠 `CoreMinimal.h` + `GameplayAbility.h` 间接带进三个类声明。

---

## 五、怎么教（推进节奏）

1. 本轮只教 `.h` 一个文件（**没有 `.cpp`**）：总 md + 复制文件 md + 1 个 json。
2. ⚠️ **`TWeakObjectPtr` 是本轮核心** —— 与 `TObjectPtr` 的对比表必须讲透。
3. ⚠️ **第 6 行 include 无用但保留** —— 不许「优化」。
4. ⚠️ **第 8、9 行连续两个空行** —— 别只留一个。
5. ⚠️ **第 10 行 `/**  */` 空块注释** —— 不补内容。
6. ⚠️ **零前置声明** —— 不补 `class AActor;`。
7. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 19 `Interaction\IInteractableTarget.h`（51 行）。

---

## 六、本文件在项目里的位置

```text
现在：一张空白的问询单
往后：
├─ 第 19 轮 IInteractableTarget::GatherInteractionOptions(const FInteractionQuery&, TArray<FInteractionOption>&)
│   本文件正是那个函数的第一个形参
├─ 第 20 轮 IInteractionInstigator 用它决定「选哪个选项」
└─ S16 交互子系统：每帧构造 Query，扫附近可交互物

组⑤ 依赖链（17 → 18 → 19 → 20 → 21）：
  17 FInteractionOption（答：能做什么）  ✅
   ↓
  18 FInteractionQuery（问：谁在问）      ← 本轮
   ↓
  19 IInteractableTarget（我是可交互物）
   ↓
  20 IInteractionInstigator（我能决定交互哪个）
   ↓
  21 FLyraInteractionDurationMessage（长按交互的消息）
```

---

**下一步**：第 19 轮 `Source\LyraGame\Interaction\IInteractableTarget.h`（51 行，含 `FInteractionOptionBuilder` + `IInteractableTarget` 接口，会 include 17、18 两个文件）。