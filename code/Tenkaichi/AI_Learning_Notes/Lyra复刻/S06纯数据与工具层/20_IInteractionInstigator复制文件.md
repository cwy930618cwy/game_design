# 20 — `Interaction\IInteractionInstigator.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\IInteractionInstigator.h`（**31 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\IInteractionInstigator.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`/** */` 块注释已全部译成中文，`/**` `*/` 保留）。
>
> ⚠️ **目录已存在**：`Source\LyraGame\Interaction\`。
> ⚠️ **本轮无 `.cpp`** —— 31 行全在头文件里。
> ⚠️ **第 28~33 行是一个 6 行的类说明块注释**（源项目 4 行英文 + 首尾星号），已整块译成中文。
> ⚠️ **与 19 号的接口写法完全一致**：两个类都用 `GENERATED_BODY()`，`UINTERFACE` 都带 `MinimalAPI` + `meta`。
> ⚠️ **本文件只有一个方法** —— 但返回值是 `FInteractionOption`（按值返回），且形参带 `const TArray&`。

---

## 一、先看全貌

```text
19 号与 20 号是一对互补接口：

19 号 IInteractableTarget（我是可交互物）
    └─ GatherInteractionOptions(Query, Builder)
       「我能做什么」→ 往数组里塞 N 条选项

20 号 IInteractionInstigator（我能决定该交互哪个）  ← 本轮
    └─ ChooseBestInteractionOption(Query, Options)
       「这些选项里选哪一条」→ 返回一条

为什么需要 20 号：
├─ 玩家站在两个物体中间，两边都报「我能交互」
├─ Options 数组里就有 2+ 条
├─ 谁来选？总不能让玩家同时开两个门
└─ 让实现者决定：离得最近的？朝向最正的？优先级最高的？

源项目给出的典型场景（第 19~23 行注释）：
    「有些游戏会给玩家弹一个菜单，让玩家自己选要做哪个交互」
    「假设你的 ULyraGameplayAbility_Interact 子类生成了不止一条选项」
    「这个接口让实现者从多条里挑一条」
```

---

## 二、`IInteractionInstigator.h`（31 行代码 / 48 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型全家桶
#include "CoreMinimal.h"
// 引入技能基类；源项目原文如此（本文件实际只用 FInteractionQuery 与 FInteractionOption）
#include "Abilities/GameplayAbility.h"
// 引入交互选项结构体；FInteractionOption 的完整定义与 IInteractableTarget 前置声明都在这里
#include "InteractionOption.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "IInteractionInstigator.generated.h"

// 前置声明交互查询结构体；第 30 行形参 const FInteractionQuery& 只用引用，前置声明够
// ★ 用 struct 不用 class —— FInteractionQuery 是 USTRUCT
struct FInteractionQuery;

/**  */
// 声明 UINTERFACE；★ 与 19 号完全相同的两个说明符
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UInteractionInstigator : public UInterface
{
	// ★ 与 19 号一样用 GENERATED_BODY()，不是 15 号的 GENERATED_UINTERFACE_BODY
	GENERATED_BODY()
};

/**
 * 实现这个接口可以给交互流程加一个「仲裁者」。
 * 例如：有些游戏会给玩家弹一个菜单，让玩家自己选要执行哪种交互。
 * 这让你能从多个匹配结果里挑一条（前提是你的 ULyraGameplayAbility_Interact 子类
 * 生成了不止一条选项）。
 */
// 接口本体；★ 不继承任何东西
// ★ 只有一个方法 —— 与 19 号的两个方法形成对比
class IInteractionInstigator
{
	// ★ 与 19 号一样用 GENERATED_BODY()
	GENERATED_BODY()

public:
	/** 当存在不止一条选项需要裁决时会被调用。 */
	// 纯虚函数：派生类必须实现，从多条选项里挑出一条
	// ★ 返回值是 FInteractionOption（按值返回，不是引用 / 指针）
	// ★ 形参一 const FInteractionQuery& —— 查询参数（18 号结构体）
	// ★ 形参二 const TArray<FInteractionOption>& —— ★ const 引用，只读不写
	virtual FInteractionOption ChooseBestInteractionOption(const FInteractionQuery& InteractQuery, const TArray<FInteractionOption>& InteractOptions) = 0;
};
```

---

## 本段新元素

### ① 与 19 号是「互补接口」（第 13~31 行）

```text
两个接口解决交互流程的两端：

┌─────────────────────────────────────────────────────────┐
│ 19 号 IInteractableTarget（我是可交互物）                 │
│   GatherInteractionOptions(Query, Builder)              │
│   → 往 TArray<FInteractionOption> 里塞 N 条              │
│   职责：「我能做什么」                                    │
└─────────────────────────────────────────────────────────┘
                            ↓ 得到 Options 数组（可能 2+ 条）
┌─────────────────────────────────────────────────────────┐
│ 20 号 IInteractionInstigator（我能决定该交互哪个）        │
│   ChooseBestInteractionOption(Query, Options)           │
│   → 从数组里返回 1 条                                    │
│   职责：「这些里选哪一条」                                │
└─────────────────────────────────────────────────────────┘

为什么拆成两个接口而不是一个：
├─ 大多数 Actor 只需要实现 19 号（能交互就行）
├─ 只有「需要裁决」的场景才实现 20 号
├─ 拆开后 19 号的实现者不用被迫写一个「永远返回第一条」的 ChooseBest
└─ 单一职责：一个负责「报菜单」，一个负责「点菜」

典型实现者：
├─ 19 号：宝箱 / 门 / 拾取物 / NPC
└─ 20 号：玩家控制器（需要弹选择菜单时）/ 交互子系统
```

### ② 唯一的 6 行类说明块注释（第 28~33 行）

```cpp
/**
 * Implementing this interface allows you to add an arbitrator to the interaction process.  For example,
 * some games present the user with a menu to pick which interaction they want to perform.  This will allow you
 * to take the multiple matches (Assuming your ULyraGameplayAbility_Interact subclass generates more than one option).
 */

// 本讲义译法
/**
 * 实现这个接口可以给交互流程加一个「仲裁者」。
 * 例如：有些游戏会给玩家弹一个菜单，让玩家自己选要执行哪种交互。
 * 这让你能从多个匹配结果里挑一条（前提是你的 ULyraGameplayAbility_Interact 子类
 * 生成了不止一条选项）。
 */
```

```text
★ 本文件唯一的「有内容」块注释，也是 S06 里最长的类说明之一

├─ 源项目 4 行英文正文（含首尾的 /** 与 */，共 6 行）
├─ 逐行译成中文，保持 5 行结构
├─ `ULyraGameplayAbility_Interact` 是**类名，不翻译**
├─ ★ 与 19 号的 5 处 `/**  */` 空注释形成鲜明对比：
│   19 号全留空，20 号这里写了 4 行
└─ 铁律：整块译，不改行数结构（4 行正文 + 首尾）
```

### ③ 按值返回 `FInteractionOption`（第 30 行）

```cpp
virtual FInteractionOption ChooseBestInteractionOption(const FInteractionQuery& InteractQuery, const TArray<FInteractionOption>& InteractOptions) = 0;
```

```text
★ 返回值是**按值**，不是 const& 也不是指针

为什么按值返回：
├─ 实现者可能返回数组里的某一条（拷贝一份）
├─ 也可能返回一条新构造的（比如「全部取消」选项）
├─ 按值返回两种情况都能表达
└─ FInteractionOption 是 USTRUCT，按值传递是标准做法

对比其他两种写法的缺点：
├─ 若返回 const FInteractionOption&：
│   实现者无法返回新构造的对象（引用必须有实体）
│   且若返回数组元素引用，调用方修改数组后会悬空
└─ 若返回 FInteractionOption*：
│   要处理 nullptr（没有合适选项时）
│   而按值可以返回「空选项」表示没选中

★ 与 19 号的 GatherInteractionOptions 形成对照：
│   19 号：void + 往 Builder 里塞（输出通过引用参数）
└─ 20 号：按值返回（输出通过返回值）
```

### ④ `const TArray<FInteractionOption>&` 是 const 引用（第 30 行）

```cpp
const TArray<FInteractionOption>& InteractOptions
```

```text
★ 与 19 号 Builder 里的 `TArray<FInteractionOption>&`（非 const）形成对比

| | 19 号 Builder::Options | 20 号 形参 InteractOptions |
|---|---|---|
| 写法 | `TArray<...>&` | `const TArray<...>&` |
| 能否修改 | ✅ 能 Add | ❌ 只读 |
| 为什么 | 要往里塞选项 | 只是从里面挑一条 |

★ 为什么用引用不按值：
  TArray 按值传会深拷贝整个数组（每个 FInteractionOption 含 7 个字段），开销大

★ 为什么加 const：
  仲裁者只需要「看」有哪些选项，不该增删改
```

### ⑤ `UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))` 与 19 号完全一样（第 13 行）

```cpp
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
```

```text
★ 逐字与 19 号第 61 行相同

├─ MinimalAPI：只为本模块生成最少反射代码
├─ meta = (CannotImplementInterfaceInBlueprint)：禁止蓝图实现
├─ 为什么这里也禁蓝图：
│   形参是 const TArray<FInteractionOption>& —— 蓝图无法表达 TArray 引用
│   （蓝图的数组是值语义）
└─ ★ `meta = ` 的空格不能省

★ 15 号是空括号，19/20 号都是这两个说明符
  说明 19/20 是同一时期写的（同一批），15 号是老代码
```

### ⑥ 两个类都用 `GENERATED_BODY()`（第 16 / 26 行）

```cpp
class UInteractionInstigator : public UInterface
{
	GENERATED_BODY()          // ← 不是 GENERATED_UINTERFACE_BODY
};

class IInteractionInstigator
{
	GENERATED_BODY()          // ← 不是 GENERATED_IINTERFACE_BODY
};
```

```text
★ 与 19 号完全一致（新写法，UE5）

对比三份接口文件：
| 文件 | U 类宏 | I 类宏 |
|---|---|---|
| 15 号 LyraAbilitySourceInterface | GENERATED_UINTERFACE_BODY | GENERATED_IINTERFACE_BODY |
| 19 号 IInteractableTarget | GENERATED_BODY | GENERATED_BODY |
| 20 号 IInteractionInstigator | GENERATED_BODY | GENERATED_BODY |

★ 铁律：各写各的，不许统一
```

### ⑦ `ULyraGameplayAbility_Interact` 是类名不翻译（第 21 行）

```text
源项目注释里提到的类：
├─ ULyraGameplayAbility_Interact —— 交互技能的基类
├─ 命名规则：U 前缀（UCLASS）+ Lyra 前缀 + GameplayAbility_XXX
├─ ★ 是类名，注释里提到它时不翻译
├─ 它会在 S10 之后才建（本阶段只有接口）
└─ 本接口的调用方就是它的子类
```

### ⑧ 「arbitrator」为什么译成「仲裁者」（第 19~23 行）

```text
├─ 原文：add an arbitrator to the interaction process
├─ arbitrator 直译：仲裁人 / 裁决者
├─ 这里指的是「在多条选项里做裁决」的那个角色
├─ 译成「仲裁者」保留原词的法律/裁决语义
└─ 与「选择器」相比，「仲裁者」更贴近原文的分量
```

### ⑨ 本文件与 19 号的 include 对比

```text
19 号 include：
├─ CoreMinimal.h
├─ Abilities/GameplayAbility.h      ← 用了 FGameplayTag / FGameplayEventData
├─ InteractionOption.h
└─ IInteractableTarget.generated.h

20 号 include（本文件）：
├─ CoreMinimal.h
├─ Abilities/GameplayAbility.h      ← ★ 一个类型都不用，属于从 19 号抄来的
├─ InteractionOption.h              ← 用了 FInteractionOption
└─ IInteractionInstigator.generated.h

★ 第 6 行 GameplayAbility.h 在本文件是多余的：
  只有一个方法，形参是 FInteractionQuery 与 TArray<FInteractionOption>，
  返回值是 FInteractionOption —— 全都不来自 GameplayAbilities 模块
★ 铁律：照抄不删
```

### ⑩ 只有一处前置声明（第 10 行）

```cpp
struct FInteractionQuery;
```

```text
├─ 与 19 号第 21 行完全一样
├─ 为什么只需前置声明：第 30 行是函数声明 + const 引用形参
├─ 为什么用 struct：FInteractionQuery 是 USTRUCT
└─ ★ `FInteractionOption` 不需要前置声明 —— 第 7 行 include 了完整定义
   （因为第 30 行**按值返回**它，必须知道 sizeof）
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\Interaction\`（已存在） |
| 行数 | 代码 31 行 / 含注释 48 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 6 行 | `#include "Abilities/GameplayAbility.h"` —— **一个类型都不用，照抄不删** |
| 第 10 行 | `struct FInteractionQuery;` —— **用 struct** |
| 第 12 行 | `/**  */` —— 空块注释（UINTERFACE 之前） |
| 第 13 行 | `UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))` —— **与 19 号逐字相同** |
| 第 14 行 | `class UInteractionInstigator : public UInterface` |
| 第 16 行 | `GENERATED_BODY()` —— **不是 GENERATED_UINTERFACE_BODY** |
| **第 28~33 行** | **6 行类说明块注释**（4 行正文 + 首尾）—— 已整块译中文 |
| 第 24 行 | `class IInteractionInstigator` —— **不继承任何东西** |
| 第 26 行 | `GENERATED_BODY()` —— **不是 GENERATED_IINTERFACE_BODY** |
| 第 29 行 | `/** 当存在不止一条选项需要裁决时会被调用。 */` —— 单行块注释已译 |
| 第 30 行 | 返回值是 **`FInteractionOption`（按值）**，不是引用 / 指针 |
| 第 30 行 | `const TArray<FInteractionOption>&` —— **const 引用** |
| 方法数 | **只有 1 个**（对比 19 号 2 个） |
| 第 31 行 | `};` 类收尾**带分号** |

---

## 与 19 号的并排对照

```text
┌────────────────────────┬────────────────────────────────────────┐
│        19 号            │              20 号（本轮）              │
├────────────────────────┼────────────────────────────────────────┤
│ IInteractableTarget    │ IInteractionInstigator                 │
│ 「我是可交互物」         │ 「我能决定该交互哪个」                   │
├────────────────────────┼────────────────────────────────────────┤
│ 2 个方法                │ 1 个方法                                │
│ GatherInteractionOptions│ ChooseBestInteractionOption            │
│   void + Builder&       │   返回 FInteractionOption（按值）        │
│ CustomizeEventData      │ （无）                                  │
│   { } 空实现            │                                        │
├────────────────────────┼────────────────────────────────────────┤
│ 5 处 /**  */ 空注释     │ 1 处空 + 1 处 5 行说明                  │
│ 另有 FInteractionOptionBuilder 辅助类 │ 无辅助类                    │
├────────────────────────┼────────────────────────────────────────┤
│ include 3 个            │ include 3 个（第 6 行多余）             │
│ 1 处前置声明            │ 1 处前置声明                            │
├────────────────────────┼────────────────────────────────────────┤
│ UINTERFACE 说明符相同   │ UINTERFACE 说明符相同                   │
│ GENERATED_BODY          │ GENERATED_BODY                         │
└────────────────────────┴────────────────────────────────────────┘
```

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\IInteractionInstigator.h:1-31`（全 31 行实查）
- `ULyraGameplayAbility_Interact`：源项目注释第 22 行提及，实际类在本阶段未建（S10 之后）
- `UINTERFACE` / `GENERATED_BODY` 在接口上下文：`UObject\Interface.h`
- `FInteractionOption`：第 17 轮定义（`InteractionOption.h`）