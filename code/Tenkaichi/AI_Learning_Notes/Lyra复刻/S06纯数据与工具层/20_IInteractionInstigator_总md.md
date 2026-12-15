# 20 — `Interaction\IInteractionInstigator.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\IInteractionInstigator.h`（**31 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\IInteractionInstigator.h`
> **⚠️ S06 第 20 个文件**，组⑤ 第 4 轮 —— 与 19 号**互补的第二半接口**。
> **⚠️ 本文件唯一的类说明块注释是 4 行英文**（源项目第 19~23 行），已整块译为中文。
> **⚠️ 只有 1 个方法**，但返回值是 `FInteractionOption` **按值**，形参带 `const TArray&`。
> ✅ **本轮可独立编译**：依赖 17 号（已建）+ 18 号（前置声明即可）。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：19 号是「**我这份菜单上有什么**」，20 号是「**这么多菜单，点哪道菜**」。

```text
场景：玩家站在两个物体中间

├─ 宝箱实现 19 号 → 报「打开宝箱」「检查宝箱」2 条
├─ 门实现 19 号   → 报「开门」1 条
└─ 合起来 Options 数组里有 3 条

问题：总不能让玩家同时开箱又开门
     谁来决定？

答案：让某个对象实现 20 号接口 ChooseBestInteractionOption
     └─ 返回「离得最近的那条」或「朝向最正的那条」
        或者干脆弹一个菜单让玩家自己选

源项目注释原文的场景（第 20~22 行）：
    「some games present the user with a menu to pick which interaction
      they want to perform」
    —— 用菜单让玩家自己挑
```

**两个接口的职责边界**：

| | 19 号 `IInteractableTarget` | 20 号 `IInteractionInstigator` |
|---|---|---|
| 回答 | 我能做什么（0~N 条） | 这么多条选哪个（1 条） |
| 方法数 | 2 个（1 必现 + 1 可选） | **1 个**（必现） |
| 输出方式 | `void` + 往 `Builder` 里塞 | **按值返回** `FInteractionOption` |
| 谁实现 | 宝箱 / 门 / 拾取物 / NPC | PlayerController / 交互子系统 |
| 是否必实现 | 是（19 号更基础） | 否（只在需要裁决时实现） |

---

## 二、十个设计要点

### ① 与 19 号是「互补接口」（全文件）

```text
┌────────────────────────────────────────────────────────┐
│ 19 号 IInteractableTarget（我是可交互物）                │
│   GatherInteractionOptions(Query, Builder)             │
│   → 往 TArray<FInteractionOption> 里塞 N 条             │
└────────────────────────────────────────────────────────┘
             ↓ 得到 Options 数组（可能 2+ 条）
┌────────────────────────────────────────────────────────┐
│ 20 号 IInteractionInstigator（我能决定该交互哪个）       │
│   ChooseBestInteractionOption(Query, Options)          │
│   → 从数组里返回 1 条                                   │
└────────────────────────────────────────────────────────┘

为什么拆成两个接口而不是一个：
├─ 大多数 Actor 只需要实现 19 号（能交互就行）
├─ 只有「需要裁决」的场景才实现 20 号
├─ 拆开后 19 号的实现者不用被迫写一个「永远返回第一条」的 ChooseBest
└─ 单一职责：一个负责「报菜单」，一个负责「点菜」
```

### ② 唯一的 6 行类说明块注释（第 28~33 行）

```cpp
/**
 * 实现这个接口可以给交互流程加一个「仲裁者」。
 * 例如：有些游戏会给玩家弹一个菜单，让玩家自己选要执行哪种交互。
 * 这让你能从多个匹配结果里挑一条（前提是你的 ULyraGameplayAbility_Interact 子类
 * 生成了不止一条选项）。
 */
```

```text
★ 本文件唯一的「有内容」块注释，也是 S06 里最长的类说明之一

├─ 源项目是 4 行英文正文 + 首尾 /** 与 */ = 6 行
├─ 逐行译成中文，保持 6 行结构
├─ `ULyraGameplayAbility_Interact` 是**类名，不翻译**
└─ ★ 与 19 号 5 处 `/**  */` 空注释形成鲜明对比：19 号全留空，本文件写了 4 行

★ 铁律：整块译、不改行数结构
```

### ③ 按值返回 `FInteractionOption`（第 47 行）

```cpp
virtual FInteractionOption ChooseBestInteractionOption(const FInteractionQuery& InteractQuery, const TArray<FInteractionOption>& InteractOptions) = 0;
```

```text
★ 返回值是**按值**，不是 const& 也不是指针

为什么按值返回：
├─ 实现者可能返回数组里的某一条（拷贝一份）
├─ 也可能返回一条新构造的（比如「全部取消」选项）
├─ 按值两种情况都能表达
└─ FInteractionOption 是 USTRUCT，按值传递是标准做法

对比其他两种写法的缺点：
├─ 若返回 const FInteractionOption&：
│   实现者无法返回新构造的对象（引用必须有实体）
│   若返回数组元素引用，调用方修改数组后会悬空
└─ 若返回 FInteractionOption*：
│   要处理 nullptr（没有合适选项时）
│   而按值可以返回「空选项」表示没选中

★ 与 19 号的输出方式形成对照：
│   19 号：void + 往 Builder 里塞（通过引用参数输出）
└─ 20 号：按值返回（通过返回值输出）
```

### ④ `const TArray<FInteractionOption>&` 是 const 引用（第 47 行）

```cpp
const TArray<FInteractionOption>& InteractOptions
```

```text
★ 与 19 号 Builder 里的非 const 引用形成对比

| | 19 号 Builder::Options | 20 号 形参 InteractOptions |
|---|---|---|
| 写法 | `TArray<...>&` | `const TArray<...>&` |
| 能否修改 | ✅ 能 Add | ❌ 只读 |
| 为什么 | 要往里塞选项 | 只是从里面挑一条 |

为什么用引用不按值：TArray 按值传会深拷贝整个数组（每个元素含 7 个字段）
为什么加 const：仲裁者只需「看」有哪些选项，不该增删改
```

### ⑤ `UINTERFACE(MinimalAPI, meta = (...))` 与 19 号逐字相同（第 21 行）

```cpp
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
```

```text
★ 与 19 号第 61 行完全一致

├─ MinimalAPI：只为本模块生成最少反射代码
├─ meta = (CannotImplementInterfaceInBlueprint)：禁止蓝图实现
├─ 为什么这里也禁蓝图：形参是 const TArray<FInteractionOption>&
│   蓝图无法表达 C++ 数组引用（蓝图的数组是值语义）
└─ ★ `meta = ` 的空格不能省

★ 三份接口文件对比：
| 文件 | UINTERFACE 说明符 |
|---|---|
| 15 号 | 空括号 `()` |
| 19 号 | `MinimalAPI, meta = (CannotImplementInterfaceInBlueprint)` |
| 20 号 | 同上（逐字相同） |

说明 19/20 是同一批写的，15 号是老代码
```

### ⑥ 两个类都用 `GENERATED_BODY()`（第 25 / 39 行）

```text
三份接口文件对比：
| 文件 | U 类宏 | I 类宏 |
|---|---|---|
| 15 号 LyraAbilitySourceInterface | GENERATED_UINTERFACE_BODY | GENERATED_IINTERFACE_BODY |
| 19 号 IInteractableTarget | GENERATED_BODY | GENERATED_BODY |
| 20 号 IInteractionInstigator（本轮） | GENERATED_BODY | GENERATED_BODY |

★ 铁律：各写各的，不许统一（统一后剔注释比对会出现差异）
```

### ⑦ `ULyraGameplayAbility_Interact` 是类名不翻译（第 31 行）

```text
源项目注释里提到的类：
├─ ULyraGameplayAbility_Interact —— 交互技能的基类
├─ 命名规则：U 前缀（UCLASS）+ Lyra 前缀 + GameplayAbility_XXX
├─ ★ 是类名，注释里提到它时不翻译
├─ 它要到 S10 之后才建（本阶段只有接口）
└─ 本接口的调用方就是它的子类
```

### ⑧ 「arbitrator」译成「仲裁者」（第 28~33 行）

```text
├─ 原文：add an arbitrator to the interaction process
├─ arbitrator 直译：仲裁人 / 裁决者
├─ 这里指「在多条选项里做裁决」的那个角色
├─ 译成「仲裁者」保留原词的裁决语义
└─ 与「选择器」相比，「仲裁者」更贴近原文分量
```

### ⑨ 第 9 行 include 是无用的（第 9 行）

```text
19 号 include Abilities/GameplayAbility.h 是因为用了 FGameplayTag / FGameplayEventData
20 号 include 它 —— ★ 一个类型都不用

本文件实际用到的类型：
├─ FInteractionQuery（第 47 行，前置声明够）
├─ FInteractionOption（第 47 行，按值返回 → 需要完整定义）
└─ TArray（CoreMinimal 提供）

★ 第 9 行是多余的，从 19 号抄来的
★ 铁律：照抄不删
```

### ⑩ 只有一处前置声明（第 17 行）

```cpp
struct FInteractionQuery;
```

```text
├─ 与 19 号第 21 行完全一样
├─ 为什么只需前置声明：第 47 行是函数声明 + const 引用形参
├─ 为什么用 struct：FInteractionQuery 是 USTRUCT
└─ ★ FInteractionOption 不需要前置声明 —— 第 11 行 include 了完整定义
   （因为第 47 行**按值返回**它，必须知道 sizeof）
```

---

## 三、内部结构全景

```text
IInteractionInstigator.h（31 行代码 / 48 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（7）
├─ #include "Abilities/GameplayAbility.h"（9）★ 一个类型都不用，照抄
├─ #include "InteractionOption.h"（11）★ FInteractionOption 完整定义
├─ #include "IInteractionInstigator.generated.h"（13）★ 必须最后
├─ struct FInteractionQuery;（17）★ 唯一前置声明
├─ /**  */（19）★ 空块注释
├─ UINTERFACE(MinimalAPI, meta = (...))（21）★ 与 19 号逐字相同
├─ class UInteractionInstigator : public UInterface（22）
│  └─ GENERATED_BODY()（25）
├─ };（26）
├─ /** 实现这个接口可以给交互流程加一个「仲裁者」。（28~33）★ 6 行，已译中文
├─ class IInteractionInstigator（36）
│  ├─ GENERATED_BODY()（39）
│  ├─ public:（41）
│  ├─ /** 当存在不止一条选项需要裁决时会被调用。 */（42）
│  └─ ChooseBestInteractionOption = 0（47）★ 按值返回
└─ };（48）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | `TArray` | 引擎 | ✅ |
| `Abilities/GameplayAbility.h` | **本文件一个类型都不用** | GameplayAbilities | ✅ 照抄保留 |
| `InteractionOption.h` | `FInteractionOption` 完整定义（按值返回需要 sizeof） | **17 号（已建）** | ✅ |
| `FInteractionQuery` | 第 47 行形参（引用） | **18 号（已建）**，前置声明够 | ✅ |

> ✅ **本轮可独立编译**。
> ★ 组⑤ 内部依赖：19 ↔ 20 无相互依赖，都只依赖 17/18。

---

## 五、怎么教（推进节奏）

1. 本轮只教 `.h` 一个文件（**没有 `.cpp`**）：总 md + 复制文件 md + 1 个 json。
2. ⚠️ **第 28~33 行的 6 行块注释必须整块译中文**，`ULyraGameplayAbility_Interact` 保留不译。
3. ⚠️ **第 47 行返回值是按值 `FInteractionOption`** —— 不是引用、不是指针。
4. ⚠️ **形参是 `const TArray<...>&`** —— const 引用，与 19 号的非 const 引用形成对比。
5. ⚠️ **`UINTERFACE` 与 19 号逐字相同** —— 两个说明符 + `meta = ` 有空格。
6. ⚠️ **两个类都用 `GENERATED_BODY()`** —— 不是 15 号那两个专用宏。
7. ⚠️ **第 9 行 include 无用但保留**。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 21 `Interaction\LyraInteractionDurationMessage.h`（24 行）。

---

## 六、本文件在项目里的位置

```text
现在：一个没人实现的仲裁接口
往后：
├─ S16 交互子系统：Options 多于 1 条时，找实现者调 ChooseBestInteractionOption
├─ PlayerController 实现它 → 弹菜单让玩家选
└─ 交互子系统自己实现它 → 用距离 / 朝向打分自动选

组⑤ 交互系统接口（5 轮，已完成 4 轮）：
  17 FInteractionOption（答：能做什么）        ✅
   ↓
  18 FInteractionQuery（问：谁在问）            ✅
   ↓
  19 IInteractableTarget（我是可交互物）        ✅
   ↓
  20 IInteractionInstigator（我能决定交互哪个） ← 本轮
   ↓
  21 FLyraInteractionDurationMessage（长按交互的消息）  ⬜ 下一轮
```

---

**下一步**：第 21 轮 `Source\LyraGame\Interaction\LyraInteractionDurationMessage.h`（24 行，组⑤ 收尾 —— 长按交互的进度消息，回到消息系统）。