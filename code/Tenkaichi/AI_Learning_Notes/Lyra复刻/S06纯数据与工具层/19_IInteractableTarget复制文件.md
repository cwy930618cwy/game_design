# 19 — `Interaction\IInteractableTarget.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\IInteractableTarget.h`（**51 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\IInteractableTarget.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`/** */` 块注释已全部译成中文，`/**` `*/` 保留）。
>
> ⚠️ **目录已存在**：`Source\LyraGame\Interaction\`（第 17 轮已建）。
> ⚠️ **本轮无 `.cpp`** —— 51 行全在头文件里。
> ⚠️ **与 15 号接口写法不同**：本文件两个类都用 `GENERATED_BODY()`，**不是** `GENERATED_UINTERFACE_BODY` / `GENERATED_IINTERFACE_BODY`。
> ⚠️ **`UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))`** —— 两个新说明符，全工程首次。
> ⚠️ **5 处 `/**  */` 空块注释**（第 12 / 33 / 40 / 46 / 49 行），源项目原文，全部不补内容。

---

## 一、先看全貌

```text
这个头文件里装了两个东西：

① FInteractionOptionBuilder（第 13~31 行）—— 辅助类，不是接口
   ├─ 构造时接管「谁在交互」+「往哪个数组塞」
   ├─ AddInteractionOption() 塞一条选项，并自动填好 InteractableTarget
   └─ 目的：让可交互物写代码时不用每行都重复 SetInterface

② IInteractableTarget 接口（第 34~51 行）—— 两个纯虚/虚函数
   ├─ GatherInteractionOptions  纯虚 = 0，必须实现：往 Builder 里塞选项
   └─ CustomizeInteractionEventData  有空实现，可选重写：改事件数据

为什么 ① 在 ② 前面，却已经用到 IInteractableTarget？
   ├─ 第 16 行构造函数形参是 TScriptInterface<IInteractableTarget>
   ├─ 第 29/30 行成员也是
   ├─ ★ 而 IInteractableTarget 要到第 41 行才定义
   └─ 靠的是第 7 行 InteractionOption.h 里的 class IInteractableTarget; 前置声明
```

---

## 二、`IInteractableTarget.h`（51 行代码 / 89 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型全家桶
#include "CoreMinimal.h"
// 引入技能基类；本文件第 50 行用到 FGameplayTag 与 FGameplayEventData
// ★ FGameplayEventData 的完整定义来自 GameplayAbilities 模块
#include "Abilities/GameplayAbility.h"
// 引入交互选项结构体；FInteractionOption 与 IInteractableTarget 的前置声明都在这里
// ★ 第 10 行的前置声明其实是冗余的（InteractionOption.h 已经写了 class IInteractableTarget;）
#include "InteractionOption.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "IInteractableTarget.generated.h"

// 前置声明交互查询结构体；第 47 行形参 const FInteractionQuery& 只用引用，前置声明够
// ★ 为什么不用 include InteractionQuery.h：
//   第 47 行是**函数声明**且形参是引用，编译器只需知道结构体名
//   真正传给派生类的实现时才需要完整定义
struct FInteractionQuery;

/**  */
// 交互选项构造辅助类；★ 不是接口、不是 USTRUCT、不带 U 前缀
// ★ 它是一个纯 C++ 类，只活在一次 GatherInteractionOptions 调用期间
class FInteractionOptionBuilder
{
public:
	// 构造函数：接管「谁在交互」+「往哪个数组塞选项」
	// ★ 第一个形参是 TScriptInterface<IInteractableTarget> —— 按值传
	// ★ 第二个形参是 TArray<FInteractionOption>& —— 引用，因为要往里塞
	// ★ 注意两个形参在同一行，没有换行
	FInteractionOptionBuilder(TScriptInterface<IInteractableTarget> InterfaceTargetScope, TArray<FInteractionOption>& InteractOptions)
		// 成员初始化列表第一项：★ 逗号写在**下一行行首**（源项目原文风格）
		: Scope(InterfaceTargetScope)
		// 第二项
		, Options(InteractOptions)
	{
	}

	// 往数组里塞一条选项，并自动把 InteractableTarget 填成本类的 Scope
	// ★ 这是本类存在的唯一理由：省掉每个可交互物自己写 SetObject + SetInterface
	void AddInteractionOption(const FInteractionOption& Option)
	{
		// Add_GetRef 塞进去并直接返回引用，省掉「先 Add 再 [Index]」
		FInteractionOption& OptionEntry = Options.Add_GetRef(Option);
		// 统一把「谁在交互」写进去，调用方不用管
		OptionEntry.InteractableTarget = Scope;
	}

private:
	// 交互发起者（同时含 UObject 指针 + 接口指针）
	TScriptInterface<IInteractableTarget> Scope;
	// 目标数组的引用；★ 必须是引用，否则塞进去的数据会丢
	TArray<FInteractionOption>& Options;
};

/**  */
// 声明 UINTERFACE；★ 两个说明符：MinimalAPI + meta=(CannotImplementInterfaceInBlueprint)
// ★ 注意用的是 GENERATED_BODY()，不是 15 号那个 GENERATED_UINTERFACE_BODY()
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UInteractableTarget : public UInterface
{
	// ★ U 类这里用 GENERATED_BODY()（15 号用的是 GENERATED_UINTERFACE_BODY）
	GENERATED_BODY()
};

/**  */
// 接口本体；★ 同样不继承任何东西
// ★ 与 15 号的区别：本类用 GENERATED_BODY()，15 号用 GENERATED_IINTERFACE_BODY()
class IInteractableTarget
{
	// ★ I 类这里也用 GENERATED_BODY()
	GENERATED_BODY()

public:
	/**  */
	// 纯虚函数：派生类必须实现，往 OptionBuilder 里塞自己能提供的交互选项
	// ★ = 0 纯虚，与 15 号两个方法一样
	// ★ 形参一 const FInteractionQuery& —— 查询参数（第 18 号结构体）
	// ★ 形参二 FInteractionOptionBuilder& —— 非 const 引用，要往里塞东西
	virtual void GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& OptionBuilder) = 0;

	/**  */
	// 虚函数，★ 有空的函数体 { } —— 派生类可选重写，不重写就用这个空实现
	// ★ 与上面那个 = 0 形成对比：一个是「必须」，一个是「可选」
	// ★ 形参 FGameplayEventData& InOutEventData —— 非 const 引用，函数会把结果写回去
	virtual void CustomizeInteractionEventData(const FGameplayTag& InteractionEventTag, FGameplayEventData& InOutEventData) { }
};
```

---

## 本段新元素

### ① 与 15 号的接口写法差异（第 37 / 43 行 —— 本轮最大重点）

```cpp
// 15 号 LyraAbilitySourceInterface.h 的写法
UINTERFACE()
class ULyraAbilitySourceInterface : public UInterface
{
	GENERATED_UINTERFACE_BODY()          // ← U 类专用宏
};
class ILyraAbilitySourceInterface
{
	GENERATED_IINTERFACE_BODY()          // ← I 类专用宏
};

// 19 号 本文件的写法
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UInteractableTarget : public UInterface
{
	GENERATED_BODY()                     // ← 普通版！
};
class IInteractableTarget
{
	GENERATED_BODY()                     // ← 也是普通版！
};
```

```text
★ 两种写法都合法，取决于 UE 版本

├─ GENERATED_UINTERFACE_BODY / GENERATED_IINTERFACE_BODY 是「老写法」
│   UE4 时代 UINTERFACE 必须用这两个专用宏
├─ GENERATED_BODY() 是「新写法」
│   UE5 里 UHT 已经能识别 GENERATED_BODY 在 UINTERFACE 上下文中的语义，
│   自动展开成正确的代码
└─ 为什么会混用：
    Lyra 项目里 15 号是老代码（从 UE4 继承下来），
    19 号是后来写的（Epic 内部代码风格已迁移到统一用 GENERATED_BODY）

★ 铁律：源项目两个文件各用各的，不许「统一风格」
  ├─ 15 号敲 GENERATED_UINTERFACE_BODY / GENERATED_IINTERFACE_BODY
  └─ 19 号敲 GENERATED_BODY

★ 为什么不能混：
  ├─ 在 19 号写 GENERATED_UINTERFACE_BODY → 也能编过（UHT 兼容），但与源项目不一致
  └─ 在 15 号写 GENERATED_BODY → UE5 里也能编过，但同样与源项目不一致
```

### ② `UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))`（第 34 行）

```cpp
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
```

```text
★ 两个新说明符，15 号一个都没有（15 号是 UINTERFACE() 空括号）

① MinimalAPI
├─ 作用：只为「本模块内部」生成最少的反射导出代码
├─ 效果：不生成完整的 EXPORT 宏，减少 DLL 导出符号
├─ 代价：其他模块**无法**继承这个接口（只能在定义它的模块里继承）
├─ 为什么这里可以用：IInteractableTarget 的实现者（武器、宝箱、门）
│   全都在 LyraGame 模块内（ShooterCore 用蓝图实现，不需要 C++ 继承）
└─ 对比 15 号不加 MinimalAPI：因为 ULyraWeaponInstance 等实现在别的 GameFeature 模块

② meta = (CannotImplementInterfaceInBlueprint)
├─ 作用：禁止蓝图通过「Implement Interface」按钮实现这个接口
├─ 效果：蓝图里看不到这个接口，只有 C++ 能实现
├─ 为什么需要：FInteractionOptionBuilder 是纯 C++ 类，
│   蓝图无法表达「往一个 C++ 引用里塞数据」这种操作
└─ ★ 注意写法：meta 后面有空格，等号两边也有空格
    `meta = (CannotImplementInterfaceInBlueprint)` 不是 `meta=(...)`
```

### ③ `FInteractionOptionBuilder` 是什么（第 13~31 行，全工程首次）

```cpp
class FInteractionOptionBuilder
{
public:
	FInteractionOptionBuilder(TScriptInterface<IInteractableTarget> InterfaceTargetScope,
	                          TArray<FInteractionOption>& InteractOptions)
		: Scope(InterfaceTargetScope)
		, Options(InteractOptions)
	{
	}

	void AddInteractionOption(const FInteractionOption& Option)
	{
		FInteractionOption& OptionEntry = Options.Add_GetRef(Option);
		OptionEntry.InteractableTarget = Scope;
	}

private:
	TScriptInterface<IInteractableTarget> Scope;
	TArray<FInteractionOption>& Options;
};
```

```text
它是什么：
├─ 一个「作用域包装器」（scope guard 思路）
├─ 只在一次 GatherInteractionOptions 调用期间存活
├─ 三个特征：无 U 前缀、无 USTRUCT、无 GENERATED_BODY
└─ 就是普通 C++ 类（与前面所有 USTRUCT / UCLASS 都不同）

为什么需要它：
├─ 看不用 Builder 的写法有多啰嗦：
│
│     // 每个可交互物都要这么写
│     FInteractionOption Opt;
│     Opt.InteractableTarget.SetObject(this);
│     Opt.InteractableTarget.SetInterface(Cast<IInteractableTarget>(this));
│     Opt.Text = FText::FromString("打开");
│     Options.Add(Opt);
│     // 塞 5 条就得重复 5 遍前两行
│
├─ 用 Builder 之后：
│
│     FInteractionOption Opt;
│     Opt.Text = FText::FromString("打开");
│     Builder.AddInteractionOption(Opt);
│     // InteractableTarget 由 Builder 统一填，一条都不用写
│
└─ ★ 这就是「把重复的 SetObject + SetInterface 收进一个地方」

两个成员：
├─ Scope（TScriptInterface）—— 按值存，构造时拷贝一份
│   为什么不存引用：TScriptInterface 很小（两个指针），按值更安全
└─ Options（TArray<FInteractionOption>&）—— ★ 必须是引用
    如果写成按值，塞进去的选项全在这个 Builder 自己的一份拷贝里，
    函数返回后就丢了 → 调用方拿到空数组

Add_GetRef 是什么：
├─ TArray 的成员函数，等价于：
│   int32 Idx = Options.Add(Option);
│   return Options[Idx];
├─ 但少一次索引计算，且写法更短
└─ 返回的是**引用**，所以可以直接 OptionEntry.InteractableTarget = Scope;
```

### ④ `IInteractableTarget` 在前置声明 vs 完整定义之前就被用了（第 16 / 29 行）

```cpp
// 第 13 行 —— FInteractionOptionBuilder 开始
class FInteractionOptionBuilder
{
public:
	FInteractionOptionBuilder(TScriptInterface<IInteractableTarget> InterfaceTargetScope, ...)  // 第 16 行
	...
private:
	TScriptInterface<IInteractableTarget> Scope;      // 第 29 行
};

// 第 34 行 —— UINTERFACE 才开始
UINTERFACE(...)
class UInteractableTarget : public UInterface { ... };

// 第 41 行 —— IInteractableTarget 才定义
class IInteractableTarget { ... };
```

```text
★ 一个「违反直觉但合法」的顺序

├─ 第 16 / 29 行用到了 IInteractableTarget
├─ 而 IInteractableTarget 直到第 41 行才定义
├─ 中间隔了 25 行

为什么能编过：
├─ 第 7 行 #include "InteractionOption.h"
├─ 而 InteractionOption.h 第 17 行有：class IInteractableTarget;
│   （第 17 轮的文件，你已敲过）
└─ 所以进入本文件时，IInteractableTarget 已经是个「已知类型名」

为什么 TScriptInterface 只需前置声明：
├─ TScriptInterface<T> 内部存的是 void* + UObject*，不需要 sizeof(T)
└─ 只要 T 是个类型名就够

★ 这解释了第 10 行的现象：
  struct FInteractionQuery; 是本文件唯一的前置声明，
  而 IInteractableTarget 的声明「免费」从 InteractionOption.h 拿来了
```

### ⑤ 第 10 行前置声明 `FInteractionQuery` 的必要性（第 47 行）

```cpp
struct FInteractionQuery;

...
virtual void GatherInteractionOptions(const FInteractionQuery& InteractQuery, ...) = 0;
```

```text
├─ 第 47 行只是**函数声明**（纯虚 = 0，没有函数体）
├─ 形参是 const 引用 —— 编译器只需知道「FInteractionQuery 是个结构体」
├─ 不需要知道它有几个字段
└─ 所以前置声明足够

★ 对比：如果第 47 行有函数体、且里面访问了 InteractQuery.RequestingAvatar，
  那就必须 include "InteractionQuery.h"

★ 为什么用 struct 不用 class：
  FInteractionQuery 是 USTRUCT（18 号），UE 约定 USTRUCT 用 struct
```

### ⑥ 纯虚 `= 0` 与空实现 `{ }` 的对比（第 47 / 50 行）

```cpp
// 必须实现
virtual void GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& OptionBuilder) = 0;

// 可选重写
virtual void CustomizeInteractionEventData(const FGameplayTag& InteractionEventTag, FGameplayEventData& InOutEventData) { }
```

```text
| | GatherInteractionOptions | CustomizeInteractionEventData |
|---|---|---|
| 后缀 | `= 0` 纯虚 | `{ }` 空函数体 |
| 派生类义务 | **必须**实现 | 可选，不写就用空实现 |
| 为什么 | 每个可交互物的「能做什么」完全不同，不可能给默认值 | 「改事件数据」是可选增强，多数物体不需要 |

★ 注意 `{ }` 的写法：大括号之间**有一个空格**，不是 `{}` 也不是分行
  （对比 15 号 .cpp 的 `{}` 无空格、13 号的分行）

★ 这是「接口里给默认实现」的典型用法：
  C++ 允许纯虚类里有带函数体的虚函数，派生类不重写也能编译通过
```

### ⑦ `FGameplayEventData` 从哪来（第 50 行）

```cpp
virtual void CustomizeInteractionEventData(const FGameplayTag& InteractionEventTag, FGameplayEventData& InOutEventData) { }
```

```text
├─ FGameplayEventData 是 USTRUCT，声明在 GameplayAbilities 模块
├─ 本文件第 6 行 #include "Abilities/GameplayAbility.h" 已经带进来了
├─ 里面有什么（本文件一个字段都不访问）：
│   ├─ EventTag（FGameplayTag）
│   ├─ Instigator / Target（AActor*）
│   ├─ OptionalObject / OptionalObject2（UObject*）
│   ├─ ContextHandle（FGameplayEffectContextHandle）
│   └─ EventMagnitude（float）
├─ 派生类重写时会往里塞数据，比如「这次交互是长按还是短按」
└─ ★ 非 const 引用 —— 函数要把结果写回去
```

### ⑧ `FGameplayTag` 也是首次在本目录出现（第 50 行）

```text
├─ 本组前两轮（17/18）都没用到 FGameplayTag
├─ 第 50 行 const FGameplayTag& InteractionEventTag —— 用引用，不需完整定义？
│   实际上 GameplayAbility.h 已经带进了完整定义
├─ 它是什么：GameplayTag 的句柄（内部只有一个 FName）
├─ 用途：标识「这次交互是哪个事件」（长按 / 短按 / 特殊键）
└─ 与 21 号 FLyraInteractionDurationMessage 会用同一套标签体系
```

### ⑨ 五处 `/**  */` 空块注释（第 12 / 33 / 40 / 46 / 49 行）

```cpp
/**  */
class FInteractionOptionBuilder

/**  */
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))

/**  */
class IInteractableTarget

	/**  */
	virtual void GatherInteractionOptions(...) = 0;

	/**  */
	virtual void CustomizeInteractionEventData(...) { }
```

```text
★ 本文件 5 处空块注释 —— S06 里最多的一份

├─ 全部只有两个空格，无任何内容
├─ Epic 在这份文件里把「该写文档」的地方全留空了
├─ 铁律：不补内容、不删这行
└─ 对比 18 号：1 处空 + 3 处有内容
```

### ⑩ 成员初始化列表的逗号写在行首（第 17~18 行）

```cpp
FInteractionOptionBuilder(TScriptInterface<IInteractableTarget> InterfaceTargetScope, TArray<FInteractionOption>& InteractOptions)
	: Scope(InterfaceTargetScope)
	, Options(InteractOptions)
{
}
```

```text
★ 逗号在**下一行行首**，不是上一行行尾

├─ 两种风格都合法：
│   ├─ 风格 A（本文件）：`	: A(x)` 换行 `	, B(y)`
│   └─ 风格 B：`	: A(x),` 换行 `	  B(y)`
├─ UE 官方代码 predominantly 用风格 A
├─ 对比 15/16 号：那两处只有**一个**成员初始化项，看不出风格
└─ ★ 本文件是第一次出现「多个成员初始化项」，所以风格才显现出来
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | `Source\LyraGame\Interaction\`（已存在） |
| 行数 | 代码 51 行 / 含注释 89 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 7 行 | `#include "InteractionOption.h"` —— 带进 `class IInteractableTarget;` 前置声明 |
| 第 10 行 | `struct FInteractionQuery;` —— **唯一的前置声明，用 struct** |
| 空块注释 | **5 处**（第 12 / 33 / 40 / 46 / 49 行），全部不补内容 |
| 第 13 行 | `class FInteractionOptionBuilder` —— **无 U 前缀、无 GENERATED_BODY** |
| 第 16 行 | 构造函数两个形参**写在同一行** |
| 第 17 / 18 行 | 逗号在**行首**（`: Scope(...)` 换行 `, Options(...)`） |
| 第 24 行 | `Options.Add_GetRef(Option)` —— **Add_GetRef 不是 Add** |
| 第 29 行 | `TScriptInterface<IInteractableTarget> Scope;` —— **按值** |
| 第 30 行 | `TArray<FInteractionOption>& Options;` —— **必须是引用 &** |
| 第 34 行 | `UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))` —— **两个说明符，`meta =` 有空格** |
| 第 37 行 | `GENERATED_BODY()` —— **不是 GENERATED_UINTERFACE_BODY** |
| 第 41 行 | `class IInteractableTarget` —— **不继承任何东西** |
| 第 43 行 | `GENERATED_BODY()` —— **不是 GENERATED_IINTERFACE_BODY** |
| 第 47 行 | `... = 0;` —— **纯虚，派生类必须实现** |
| 第 50 行 | `... { }` —— **大括号间有一个空格**，可选重写 |
| 第 51 行 | `};` 类收尾**带分号** |

---

## 两个接口类名对照（容易写错）

```text
本文件定义的两个类：
├─ UInteractableTarget   ← U 开头，继承 UInterface，空壳
└─ IInteractableTarget   ← I 开头，不继承任何东西，本体

★ 只差第一个字母，其余完全一致 —— UHT 硬规则

17 号文件里已经用过的名字：
├─ FInteractionOption.InteractableTarget   ← 字段名（不是类型）
└─ class IInteractableTarget;              ← 前置声明（就是这个文件的 I 类）
```

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\IInteractableTarget.h:1-51`（全 51 行实查）
- `UINTERFACE` / `GENERATED_BODY` 在接口上下文：`UObject\Interface.h`
- `TScriptInterface`：`CoreUObject\Public\UObject\ScriptInterface.h`
- `TArray::Add_GetRef`：`Core\Public\Containers\Array.h`
- `FGameplayEventData` / `FGameplayTag`：`GameplayAbilities\Public\Abilities\GameplayAbility.h` 与 `GameplayTags\Public\GameplayTagContainer.h`