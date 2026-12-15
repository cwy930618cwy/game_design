# 18 — `Interaction\InteractionQuery.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\InteractionQuery.h`（**28 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\InteractionQuery.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`/** */` 块注释已全部译成中文，`/**` `*/` 保留）。
>
> ⚠️ **目录已存在**：`Source\LyraGame\Interaction\`（第 17 轮已建）。
> ⚠️ **本轮无 `.cpp`** —— 28 行全在头文件里，三个字段零成员函数。
> ⚠️ **全工程第一次出现 `TWeakObjectPtr`** —— 与前面的 `TObjectPtr` 完全不同，见「本段新元素 ①」。
> ⚠️ **一个前置声明都没有** —— `AActor` / `AController` / `UObject` 全靠间接包含，源项目原文如此。

---

## 一、先看全貌

```text
FInteractionQuery 装了什么（3 个字段，全是弱指针）：

┌─ 谁在发起交互
│   RequestingAvatar      TWeakObjectPtr<AActor>       ← 发起交互的 Pawn
│   RequestingController  TWeakObjectPtr<AController>  ← 发起交互的控制器
└─ 附加数据
    OptionalObjectData    TWeakObjectPtr<UObject>      ← 任意额外数据（泛型插槽）

★ 三个字段清一色 TWeakObjectPtr，一个强引用都没有
★ 这就是「查询参数」的设计：用完即弃，不延长任何对象的生命周期
```

**它和 17 号的分工**：

| | 17 号 `FInteractionOption` | 18 号 `FInteractionQuery` |
|---|---|---|
| 方向 | **输出**（能做什么） | **输入**（谁来问） |
| 内容 | 目标 + 文字 + 技能 + 控件 | 发起者 + 控制器 + 附加数据 |
| 何时用 | 扫完可交互物后填出来给 UI | 调用 `GatherInteractionOptions` 时传进去 |

---

## 二、`InteractionQuery.h`（28 行代码 / 52 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型全家桶；TWeakObjectPtr 就在这里
#include "CoreMinimal.h"
// 引入技能基类头文件；源项目原文如此（本文件三个字段一个都不用技能类型）
// ★ 属于「多 include 但无害」，铁律要求照抄不删
#include "Abilities/GameplayAbility.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "InteractionQuery.generated.h"


/**  */
// 声明为蓝图可见的结构体；★ 交互 UI 是蓝图写的，要能构造查询
// ★ 没有 Const —— 查询参数是可写数据
USTRUCT(BlueprintType)
// 交互查询参数；告诉可交互物「是谁在问」以及「附带什么额外信息」
// ★ 三个字段清一色 TWeakObjectPtr —— 不延长任何对象生命周期
struct FInteractionQuery
{
	// UHT 生成的样板代码；★ 必须是结构体里第一件事
	GENERATED_BODY()

public:
	/** 发起请求的 Pawn。 */
	// 只有 BlueprintReadWrite，没有 EditAnywhere —— 运行时由 C++ 填
	// ★ TWeakObjectPtr 不是 TObjectPtr：弱引用不阻止 GC 回收
	// ★ 为什么用弱引用：查询是「一帧内用完即弃」的临时参数，
	//    持有强引用会平白延长 Avatar 的生命周期，造成内存泄漏式悬挂
	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<AActor> RequestingAvatar;

	/** 允许单独指定一个控制器 —— 它不必与发起 Avatar 的拥有者相同。 */
	// 说明符与上面逐字相同
	// ★ 为什么能与 Avatar 的 Owner 不同：比如观战 / 远程操控（用 A 的视角操作 B）
	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<AController> RequestingController;

	/** 一个通用 UObject 插槽，用来塞入交互所需的额外数据 */
	// ★ 类型是 UObject 而不是具体子类：泛型插槽，各交互自己 Cast
	// ★ 典型用法：塞一个 ULyraInteractionContext / 一张配置表 / 一个 Payload 结构
	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<UObject> OptionalObjectData;
};
```

---

## 本段新元素

### ① `TWeakObjectPtr` 全工程首次出现（第 19 / 23 / 27 行）

```cpp
TWeakObjectPtr<AActor> RequestingAvatar;
TWeakObjectPtr<AController> RequestingController;
TWeakObjectPtr<UObject> OptionalObjectData;
```

```text
★ 这是本轮最核心的知识点，也是与前 17 个文件最大的差异

它是什么：
├─ UObject 的「弱引用」包装
├─ 内部存两样东西：
│   ├─ FWeakObjectPtr（序列号 + 对象索引，用来验证对象还活着）
│   └─ 不持有任何强引用
└─ 对象被 GC 回收后，弱指针自动变成「无效」，不会野指针

与 TObjectPtr 的对比（关键）：

| | TObjectPtr<T> | TWeakObjectPtr<T> |
|---|---|---|
| GC 是否追踪 | ✅ 是（强引用） | ❌ 否（弱引用） |
| 对象存活 | 由它保证不会被回收 | 不保证，随时可能没 |
| 访问方式 | 直接 -> 和 * | 必须先 .Get() 判空 |
| 用在哪 | 成员变量、长期持有 | 临时参数、观察者、缓存 |
| 第 17 号用于 | TargetAbilitySystem（第 73 行） | — |
| 第 18 号用于 | — | 全部三个字段 |

为什么这里必须用弱引用：
├─ 查询参数是「一帧内用完即弃」的临时数据
├─ 如果存强引用，每次查询都会把 Avatar / Controller 的引用计数加 1
├─ 用完忘了清 → 对象永远不回收 → 内存泄漏
└─ 更糟：对象本该销毁了却因为被查询参数持有而活着 → 逻辑错乱

正确用法：
    FInteractionQuery Query;
    Query.RequestingAvatar = MyPawn;      // 赋值直接给裸指针即可

    // 取用时必须判空
    if (AActor* Avatar = Query.RequestingAvatar.Get())
    {
        // 用 Avatar
    }

★ 常见错误：Query.RequestingAvatar->GetActorLocation()
  → TWeakObjectPtr 没有 operator-> ，直接编译报错

★ 另一个常见错误：忘了判空直接用 .Get() 的返回值
  → 对象已回收时 .Get() 返回 nullptr，解引用崩溃
```

### ② `TWeakObjectPtr<AActor>` 却没有任何 `AActor` 前置声明（第 19 行）

```cpp
UPROPERTY(BlueprintReadWrite)
TWeakObjectPtr<AActor> RequestingAvatar;
```

```text
★ 第 9 行是空行，第 10 行直接就是 /**  */ —— 全文件零前置声明

前面 17 个文件里：
├─ 09 号：class UObject; class APlayerState;
├─ 10 号：class UObject; class APlayerState;
├─ 11 号：class UObject; class APlayerController; class APlayerState; struct FFrame;
├─ 12 号：class UObject; struct FLyraVerbMessageReplication; struct FNetDeltaSerializeInfo;
├─ 13 号：class UObject;
├─ 15 号：class UObject; class UPhysicalMaterial; struct FGameplayTagContainer;
├─ 17 号：class IInteractableTarget; class UUserWidget;
└─ 18 号：**零个**

为什么能编过：
├─ CoreMinimal.h → 引擎基础链，间接带进 AActor / AController / UObject 的声明
├─ 第 6 行 GameplayAbility.h 也会带进一大批
├─ 这种依赖「能编过但脆弱」，改 include 顺序可能就断
└─ ★ 铁律：源项目原文如此，照抄不补
   （对比 14 号也是零前置声明）
```

### ③ 第 6 行 include 了 `GameplayAbility.h` 却一个类型都没用（第 6 行）

```cpp
#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"      // ← 本文件三个字段全都不是技能类型
#include "InteractionQuery.generated.h"
```

```text
├─ 三个字段类型：AActor / AController / UObject —— 全都来自 CoreMinimal
├─ GameplayAbility.h 带来的 UGameplayAbility / UAbilitySystemComponent / FGameplayAbilitySpecHandle
│   本文件一个都不用
├─ 为什么还 include：源项目从 17 号复制过来的惯性写法
├─ 后果：编译稍慢，但功能正确
└─ ★ 铁律：源项目细节原样保留，不许「优化掉多余的 include」
```

### ④ 第 9 行是两个连续空行（第 8~10 行）

```cpp
#include "InteractionQuery.generated.h"
                        // ← 第 8 行空
                        // ← 第 9 行空
/**  */
USTRUCT(BlueprintType)
```

```text
★ 源项目第 8、9 两行都是空的 —— 连续两个空行

前面 17 个文件都没有这种写法，都是单空行分隔
├─ 这多半是 Epic 删代码时留下的痕迹
├─ 铁律：源项目细节原样保留（含特殊空白）
└─ ★ 敲的时候别只留一个空行
```

### ⑤ `UPROPERTY(BlueprintReadWrite)` 三处全无 EditAnywhere（第 18 / 22 / 26 行）

```text
├─ 三处逐字相同：`UPROPERTY(BlueprintReadWrite)`，括号里就一个说明符
├─ 都没有 EditAnywhere —— 三个字段全是运行时由 C++ 填，编辑器不该手填
├─ 都没有 Category
└─ 对比 17 号：那里有 EditAnywhere / BlueprintReadOnly 的多种组合

★ 为什么这里清一色只有 BlueprintReadWrite：
  查询参数是代码构造的，不存在「策划在编辑器里预配一个查询」的场景
```

### ⑥ `/** The requesting pawn. */` 三处英文已译中文（第 17 / 21 / 25 行）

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
├─ 三条都是单行块注释（`/** ... */` 写在一行里）
├─ 已全部译成中文，`/**` 与 `*/` 保留
└─ ★ 第 10 行的 `/**  */` 是**空的**（两个空格），不补内容
```

### ⑦ `RequestingController` 为什么不等于 Avatar 的 Owner（第 21~23 行）

```cpp
/** 允许单独指定一个控制器 —— 它不必与发起 Avatar 的拥有者相同。 */
UPROPERTY(BlueprintReadWrite)
TWeakObjectPtr<AController> RequestingController;
```

```text
源项目注释专门强调了这一点，业务上对应三种场景：

├─ 场景 1：正常情况 —— Controller == Avatar->GetController()，两者一致
├─ 场景 2：远程操控 —— 玩家 A 的 Controller 操控玩家 B 的 Pawn
│   此时 RequestingAvatar = B 的 Pawn，RequestingController = A 的 Controller
├─ 场景 3：观战 —— 旁观者的 Controller + 被观察者的 Pawn
└─ 所以两个字段**必须分开存**，不能只存 Avatar 再去 GetController()

★ 这正是「为什么需要 Query 结构」的理由：
  光凭 Avatar 一个指针，拿不到「谁在操作」的完整信息
```

### ⑧ `OptionalObjectData` 是 UObject 泛型插槽（第 25~27 行）

```cpp
/** 一个通用 UObject 插槽，用来塞入交互所需的额外数据 */
UPROPERTY(BlueprintReadWrite)
TWeakObjectPtr<UObject> OptionalObjectData;
```

```text
├─ 类型是 UObject 基类，不是具体子类 → 泛型插槽
├─ 各交互实现自己 Cast 到需要的类型：
│
│   if (UMyInteractionPayload* Payload = Cast<UMyInteractionPayload>(Query.OptionalObjectData.Get()))
│   {
│       // 用 Payload
│   }
│
├─ 典型用途：
│   ├─ 塞一个「交互上下文」对象（记录按下了哪个键）
│   ├─ 塞一张数据表（决定这次交互的选项列表）
│   └─ 塞一个 Payload 结构（携带参数）
├─ ★ 为什么也用弱引用：插槽里的对象可能随时被销毁，
│   交互系统不该因为它而阻止 GC
└─ ★ 源项目注释里的 shove in 是口语「硬塞进去」的意思
```

### ⑨ 与 17 号的分工（同为交互系统，方向相反）

```text
17 号 FInteractionOption —— 输出
    可交互物扫完后，往 TArray<FInteractionOption> 里**填**数据
    ↓ 给 UI 显示，给玩家选择

18 号 FInteractionQuery —— 输入
    调用 GatherInteractionOptions(Query, OutOptions) 时**传**进去
    ↓ 告诉可交互物：谁在问 + 附带什么

调用链：
    FInteractionQuery Query;
    Query.RequestingAvatar = PlayerPawn;
    Query.RequestingController = PlayerController;
    Query.OptionalObjectData = nullptr;

    TArray<FInteractionOption> Options;
    Target->GatherInteractionOptions(Query, Options);   // ← Query 进，Options 出
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\Interaction\`（第 17 轮已建） |
| 行数 | 代码 28 行 / 含注释 52 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 6 行 | `#include "Abilities/GameplayAbility.h"` —— **虽然一个类型都不用，照抄不删** |
| 第 8~9 行 | **连续两个空行**（源项目原文） |
| 第 10 行 | `/**  */` —— **空块注释，两个空格**，不补内容 |
| 前置声明 | **零个** —— 不补 `class AActor;` 等 |
| 第 11 行 | `USTRUCT(BlueprintType)` —— 没有 Const |
| 第 12 行 | `struct FInteractionQuery` |
| 第 16 行 | `public:` |
| 字段数 | **3 个** |
| 第 19 行 | `TWeakObjectPtr<AActor> RequestingAvatar;` —— **TWeakObjectPtr 不是 TObjectPtr** |
| 第 23 行 | `TWeakObjectPtr<AController> RequestingController;` |
| 第 27 行 | `TWeakObjectPtr<UObject> OptionalObjectData;` —— **UObject 基类，泛型插槽** |
| 第 18 / 22 / 26 行 | 三处 `UPROPERTY(BlueprintReadWrite)` —— **全都没有 EditAnywhere** |
| 三处注释 | `/** 发起请求的 Pawn。 */` 等 —— 已译中文，单行块注释 |
| 第 28 行 | `};` 结构体收尾**带分号** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\InteractionQuery.h:1-28`（全 28 行实查）
- `TWeakObjectPtr`：`CoreUObject\Public\UObject\WeakObjectPtr.h`（经 CoreMinimal.h 带进）
- 与 `TObjectPtr` 的差异说明：`CoreUObject\Public\UObject\ObjectPtr.h`
- `AActor` / `AController` / `UObject`：分别由 `GameFramework/Actor.h`、`GameFramework/Controller.h`、`UObject/UObject.h` 提供（本文件靠间接包含）