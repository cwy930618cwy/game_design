# 19 — `Interaction\IInteractableTarget.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\IInteractableTarget.h`（**51 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\IInteractableTarget.h`
> **⚠️ S06 第 19 个文件**，组⑤ 第 3 轮 —— **本组第一个 `UINTERFACE`**，也是**第二个接口文件**（15 号是第一个）。
> **⚠️ 与 15 号写法不同**：本文件两个类都用 `GENERATED_BODY()`，**不是** `GENERATED_UINTERFACE_BODY` / `GENERATED_IINTERFACE_BODY`。
> **⚠️ 文件里塞了两样东西**：一个普通 C++ 辅助类 `FInteractionOptionBuilder` + 一个接口。
> ✅ **本轮可独立编译**：依赖 17/18 两个文件（都已建）。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**「我是可交互物」的资质证书** + **「填表助手」**。

```text
宝箱、门、拾取物、NPC —— 它们都得回答同一个问题：
「我身上能做什么交互？」

没接口时的问题：
├─ 交互系统拿到一个 AActor*，不知道它能不能交互
├─ 只能靠 Cast 到各种具体类（A宝箱 / A门 / A拾取物）→ 每加一种就要改交互系统
└─ 无法扩展

有接口之后：
├─ 交互系统只问：if (Actor->Implements<UInteractableTarget>())
├─ 然后调 GatherInteractionOptions，让它自己报「我能做什么」
└─ 新增可交互物 = 实现这个接口，交互系统一行不改

第二个东西 FInteractionOptionBuilder 的作用：
├─ 让「报能做什么」这件事少写重复代码
├─ 见「二、③」
```

**两条调用路径**：

```text
路径 A：交互系统 → 可交互物（问）
  GatherInteractionOptions(Query, OptionBuilder)
      ↓ 可交互物往里塞
  OptionBuilder.AddInteractionOption(Opt)  × N 条

路径 B：交互事件发生时（改数据）
  CustomizeInteractionEventData(EventTag, InOutEventData)
      ↓ 可交互物可以改写事件数据（可选）
```

---

## 二、十个设计要点

### ① 与 15 号的接口写法差异（第 65 / 74 行）★ 本轮最大重点

```cpp
// 15 号：老写法（UE4 时代）
UINTERFACE()
class ULyraAbilitySourceInterface : public UInterface
{
	GENERATED_UINTERFACE_BODY()
};
class ILyraAbilitySourceInterface
{
	GENERATED_IINTERFACE_BODY()
};

// 19 号 本文件：新写法（UE5）
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UInteractableTarget : public UInterface
{
	GENERATED_BODY()          // ← 普通版
};
class IInteractableTarget
{
	GENERATED_BODY()          // ← 也是普通版
};
```

```text
两种写法都合法，取决于代码年龄：

├─ GENERATED_UINTERFACE_BODY / GENERATED_IINTERFACE_BODY
│   UE4 时代必须用这两个专用宏，UHT 才能生成接口代码
├─ GENERATED_BODY()
│   UE5 的 UHT 能识别接口上下文，自动展开成正确代码

为什么 Lyra 里混用：
├─ 15 号是老代码（从 UE4 继承下来，没人改）
├─ 19 号是后来写的（Epic 内部风格已统一到 GENERATED_BODY）

★ 铁律：两个文件各用各的，不许「统一风格」
  ├─ 15 号 → GENERATED_UINTERFACE_BODY / GENERATED_IINTERFACE_BODY
  └─ 19 号 → GENERATED_BODY（两个类都是）

★ 校验时若「统一」了，剔注释后与源项目比对出现 2 条差异
```

### ② `UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))`（第 61 行）

```cpp
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
```

```text
★ 两个新说明符，15 号一个都没有（15 号是空括号）

① MinimalAPI
├─ 只为「本模块内部」生成最少的反射导出代码
├─ 不生成完整 EXPORT 宏，减少 DLL 导出符号
├─ 代价：其他模块**无法**继承这个接口
├─ 为什么这里能用：实现者（武器 / 宝箱 / 门）全在 LyraGame 模块内
└─ 对比 15 号不加：ULyraWeaponInstance 等实现在别的 GameFeature 模块

② meta = (CannotImplementInterfaceInBlueprint)
├─ 禁止蓝图通过「Implement Interface」实现这个接口
├─ 蓝图里看不到它，只有 C++ 能实现
├─ 为什么必须禁：FInteractionOptionBuilder 是纯 C++ 类，
│   蓝图无法表达「往一个 C++ 引用里塞数据」
└─ ★ 写法注意：meta 后**有空格**，等号两边也有空格
    `meta = (...)` 不是 `meta=(...)`
```

### ③ `FInteractionOptionBuilder` 为什么存在（第 26~55 行）

```cpp
class FInteractionOptionBuilder
{
public:
	FInteractionOptionBuilder(TScriptInterface<IInteractableTarget> InterfaceTargetScope, TArray<FInteractionOption>& InteractOptions)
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
├─ 普通 C++ 类（无 U 前缀、无 USTRUCT、无 GENERATED_BODY）
├─ 只在一次 GatherInteractionOptions 调用期间存活
└─ 用途：把「塞选项」的重复代码收进一个地方

不用 Builder 有多啰嗦：
    // 每个可交互物都得这么写
    FInteractionOption Opt;
    Opt.InteractableTarget.SetObject(this);                            // ← 重复
    Opt.InteractableTarget.SetInterface(Cast<IInteractableTarget>(this)); // ← 重复
    Opt.Text = FText::FromString("打开");
    Options.Add(Opt);
    // 塞 5 条就重复 5 遍前两行

用 Builder 之后：
    FInteractionOption Opt;
    Opt.Text = FText::FromString("打开");
    Builder.AddInteractionOption(Opt);        // InteractableTarget 自动填
    // 一条重复都不用写

两个成员的细节：
├─ Scope（按值）：TScriptInterface 只有两个指针大小，拷贝成本可忽略
└─ Options（★ 引用）：写按值就完了 —— 塞进去的选项全在 Builder 自己那份拷贝里，
    函数返回后调用方拿到空数组，整个交互系统失效
```

### ④ `IInteractableTarget` 在前置声明阶段就被使用（第 33 / 53 行）

```cpp
// 第 26 行 —— FInteractionOptionBuilder 开始
class FInteractionOptionBuilder
{
	FInteractionOptionBuilder(TScriptInterface<IInteractableTarget> InterfaceTargetScope, ...)  // 第 33 行
	TScriptInterface<IInteractableTarget> Scope;      // 第 53 行
};

// 第 61 行 —— UINTERFACE 才开始
// 第 71 行 —— IInteractableTarget 才定义
```

```text
★ 一个「违反直觉但合法」的顺序：先用了 25 行之后才定义

为什么能编过：
├─ 第 13 行 #include "InteractionOption.h"
├─ InteractionOption.h 第 17 行有 class IInteractableTarget;
│   （第 17 轮的文件，已有这个前置声明）
└─ 所以进入本文件时类型名已知

为什么 TScriptInterface 只需前置声明：
├─ 内部存 void* + UObject*，不需要 sizeof(T)
└─ 只要 T 是个已知的类型名就够

★ 副作用：本文件第 21 行的 struct FInteractionQuery; 是**唯一**自己写的前置声明，
  IInteractableTarget 那个是「免费」从 17 号拿来的
```

### ⑤ 第 21 行 `struct FInteractionQuery;` 为什么够（第 82 行）

```cpp
struct FInteractionQuery;

...
virtual void GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& OptionBuilder) = 0;
```

```text
├─ 第 82 行只是**函数声明**（纯虚 = 0，没有函数体）
├─ 形参是 const 引用 —— 编译器只需知道「FInteractionQuery 是个结构体名」
├─ 不需要知道它有几个字段，也不需要 sizeof
└─ 前置声明足够

★ 对比：若第 82 行有函数体且访问了 InteractQuery.RequestingAvatar，
  就必须 include "InteractionQuery.h"

★ 用 struct 不用 class：FInteractionQuery 是 USTRUCT（18 号），UE 约定如此
```

### ⑥ 纯虚 `= 0` vs 空实现 `{ }`（第 82 / 88 行）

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
| 派生类 | **必须**实现 | 可选，不写用空实现 |
| 为什么 | 每个可交互物「能做什么」完全不同，不可能给默认值 | 「改事件数据」是可选增强，多数物体不需要 |

★ 注意 `{ }` 的写法：大括号之间**有一个空格**
  ├─ 不是 `{}`（15 号 .cpp 那种）
  └─ 也不是分行（13 号那种）

★ C++ 允许纯虚类里有带函数体的虚函数 —— 这是「接口给默认实现」的标准用法
```

### ⑦ `Options.Add_GetRef(Option)`（第 46 行）

```cpp
FInteractionOption& OptionEntry = Options.Add_GetRef(Option);
OptionEntry.InteractableTarget = Scope;
```

```text
├─ Add_GetRef 是 TArray 的成员函数
├─ 等价于：
    int32 Idx = Options.Add(Option);
    return Options[Idx];
├─ 但少一次索引计算，写法更短
├─ 返回**引用**，所以能直接 OptionEntry.InteractableTarget = Scope;
└─ ★ 不用 Add_GetRef 就得写 Options.Last().InteractableTarget = Scope;
```

### ⑧ 成员初始化列表的逗号在行首（第 35 / 37 行）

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
│   ├─ 本文件（风格 A）：`	: A(x)` 换行 `	, B(y)`
│   └─ 风格 B：`	: A(x),` 换行 `	  B(y)`
├─ UE 官方代码 predominantly 用风格 A
├─ 15/16 号只有**一个**初始化项，看不出风格
└─ ★ 本文件第一次出现「多个成员初始化项」，风格才显现
```

### ⑨ 五处 `/**  */` 空块注释（第 23 / 58 / 68 / 77 / 84 行）

```text
★ 本文件 5 处空块注释 —— S06 里最多的一份

├─ 分别对应：辅助类 / UINTERFACE / I 类 / 两个方法
├─ 全部只有两个空格，无任何内容
├─ Epic 把该写文档的地方全留空了
└─ 铁律：不补内容、不删这行

对比：
├─ 18 号：1 处空 + 3 处有内容
├─ 17 号：1 处空 + 多处有内容
└─ 19 号：5 处全空
```

### ⑩ `FGameplayEventData` 与 `FGameplayTag`（第 88 行）

```cpp
virtual void CustomizeInteractionEventData(const FGameplayTag& InteractionEventTag, FGameplayEventData& InOutEventData) { }
```

```text
FGameplayEventData（本文件一个字段都不访问）：
├─ 是 USTRUCT，声明在 GameplayAbilities 模块
├─ 第 10 行 #include "Abilities/GameplayAbility.h" 已带进完整定义
├─ 里面有什么：EventTag / Instigator / Target / OptionalObject / OptionalObject2 / ContextHandle / EventMagnitude
└─ 派生类重写时往里塞数据，比如「这次交互是长按还是短按」

FGameplayTag（本组第一次出现）：
├─ 内部只有一个 FName 的句柄
├─ 用途：标识「这次交互是哪个事件」（长按 / 短按 / 特殊键）
└─ 与 21 号 FLyraInteractionDurationMessage 用同一套标签体系

★ 两个形参都是 const& / &，不是指针：
  ├─ const FGameplayTag& —— 只读
  └─ FGameplayEventData& —— 非 const，函数要把结果写回去
```

---

## 三、内部结构全景

```text
IInteractableTarget.h（51 行代码 / 89 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（7）
├─ #include "Abilities/GameplayAbility.h"（10）
├─ #include "InteractionOption.h"（13）★ 带进 IInteractableTarget 前置声明
├─ #include "IInteractableTarget.generated.h"（15）★ 必须最后
├─ struct FInteractionQuery;（21）★ 唯一自己写的前置声明
├─ /**  */（23）
├─ class FInteractionOptionBuilder（26）★ 普通 C++ 类
│  ├─ public:（28）
│  ├─ 构造函数（33~40）
│  │  ├─ : Scope(...)（35）
│  │  ├─ , Options(...)（37）★ 逗号在行首
│  │  └─ { }（39~40）
│  ├─ AddInteractionOption（43~49）
│  │  ├─ Add_GetRef（46）
│  │  └─ InteractableTarget = Scope（48）
│  ├─ private:（51）
│  ├─ Scope（53）★ 按值
│  └─ Options（55）★ 引用
├─ };（56）
├─ /**  */（58）
├─ UINTERFACE(MinimalAPI, meta = (...))（61）★ 两个新说明符
├─ class UInteractableTarget : public UInterface（62）
│  └─ GENERATED_BODY()（65）★ 不是 GENERATED_UINTERFACE_BODY
├─ };（66）
├─ /**  */（68）
├─ class IInteractableTarget（71）
│  ├─ GENERATED_BODY()（74）★ 不是 GENERATED_IINTERFACE_BODY
│  ├─ public:（76）
│  ├─ /**  */（77）
│  ├─ GatherInteractionOptions = 0（82）★ 纯虚
│  ├─ /**  */（84）
│  └─ CustomizeInteractionEventData { }（88）★ 空实现
└─ };（89）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | `TArray`、`TScriptInterface` | 引擎 | ✅ |
| `Abilities/GameplayAbility.h` | `FGameplayTag`、`FGameplayEventData` | GameplayAbilities | ✅ |
| `InteractionOption.h` | `FInteractionOption` + `IInteractableTarget` 前置声明 | **17 号（已建）** | ✅ |
| `UInterface` / `GENERATED_BODY` | 接口基础设施 | `UObject/Interface.h`（经 CoreMinimal） | ✅ |
| `FInteractionQuery` | 第 82 行形参（引用） | **18 号（已建）**，本文件只需前置声明 | ✅ |

> ✅ **本轮可独立编译** —— 17/18 两个文件都已存在。
> ★ 本文件是「组⑤ 依赖链的汇聚点」：同时 include 17 号、前置声明 18 号。

---

## 五、怎么教（推进节奏）

1. 本轮只教 `.h` 一个文件（**没有 `.cpp`**）：总 md + 复制文件 md + 1 个 json。
2. ⚠️ **与 15 号的接口写法差异必须讲透**：本文件两个类都用 `GENERATED_BODY()`。
3. ⚠️ **`UINTERFACE(MinimalAPI, meta = (...))`** 两个新说明符，`meta =` 有空格。
4. ⚠️ **`FInteractionOptionBuilder` 是普通 C++ 类**（无 U 前缀、无 GENERATED_BODY）。
5. ⚠️ **`Options` 必须是引用 `&`** —— 写按值整个交互系统失效。
6. ⚠️ **5 处 `/**  */` 空块注释**，全部不补。
7. ⚠️ **初始化列表逗号在行首**（`: Scope(...)` 换行 `, Options(...)`）。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 20 `Interaction\IInteractionInstigator.h`（31 行）。

---

## 六、本文件在项目里的位置

```text
现在：一张没人贴的资质证书 + 一个填表助手
往后：
├─ S14 玩法：BP_宝箱 / BP_门 用蓝图「实现接口」—— 但本接口禁了蓝图实现！
│   → 实际做法：C++ 基类（如 ALyraTaggedActor 派生类）实现，蓝图配数据
├─ S16 交互子系统：每帧 Cast<IInteractableTarget> 并调 GatherInteractionOptions
└─ 第 20 轮 IInteractionInstigator 用它决定「选哪个选项」

组⑤ 依赖链（17 → 18 → 19 → 20 → 21）：
  17 FInteractionOption（答：能做什么）        ✅
   ↓
  18 FInteractionQuery（问：谁在问）            ✅
   ↓
  19 IInteractableTarget（我是可交互物）        ← 本轮
   ↓
  20 IInteractionInstigator（我能决定交互哪个）
   ↓
  21 FLyraInteractionDurationMessage（长按交互的消息）
```

---

**下一步**：第 20 轮 `Source\LyraGame\Interaction\IInteractionInstigator.h`（31 行，与 19 号互补的接口 —— 「我能决定该交互哪个选项」）。