# 17 — `Interaction\InteractionOption.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\InteractionOption.h`（**82 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\InteractionOption.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（`/** */` 块注释已全部译成中文，`/**` `*/` 保留）。
>
> ⚠️ **先建目录**：`Source\LyraGame\Interaction\`（一级，目前还不存在）。
> ⚠️ **本轮无 `.cpp`** —— 82 行全在头文件里，三个运算符都是 `FORCEINLINE` 行内实现。
> ⚠️ **零英文注释** —— 源项目 10 处英文注释全部已译中文，`//---` 分隔线是纯符号照抄。

---

## 一、先看全貌

```text
FInteractionOption 装了什么（7 个字段 + 3 个运算符）：

┌─ 身份（是谁）
│   InteractableTarget            TScriptInterface<IInteractableTarget>
├─ 文字（显示什么）
│   Text                          FText
│   SubText                       FText
├─ 触发方式（怎么放技能）—— 两条互斥路径
│   ├─ 路径 1：InteractionAbilityToGrant        TSubclassOf<UGameplayAbility>
│   └─ 路径 2：TargetAbilitySystem              TObjectPtr<UAbilitySystemComponent>
│              TargetInteractionAbilityHandle  FGameplayAbilitySpecHandle
├─ 外观（长什么样）
│   InteractionWidgetClass        TSoftClassPtr<UUserWidget>
└─ 比较（能否排序 / 去重）
    operator== / operator!= / operator<
```

---

## 二、`InteractionOption.h`（82 行代码 / 126 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型全家桶；FText / TSubclassOf / TSoftClassPtr / TScriptInterface / TObjectPtr 都在这里
#include "CoreMinimal.h"
// 引入技能基类头文件；UGameplayAbility / UAbilitySystemComponent / FGameplayAbilitySpecHandle 三个类型都从这里来
// ★ 来自引擎 GameplayAbilities 模块，Build.cs 里已声明，不用额外配置
#include "Abilities/GameplayAbility.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "InteractionOption.generated.h"

// 前置声明可交互目标接口；★ 写的是 I 前缀的「接口本体」，不是 U 壳
// ★ 为什么只需前置声明：TScriptInterface<T> 只要求 T 是接口类型名，不需要它的完整定义
// ★ 这个接口要到第 19 轮才建，但本文件仍能独立编译
class IInteractableTarget;
// 前置声明用户控件；第 67 行 TSoftClassPtr<UUserWidget> 的模板参数只需类型名
// ★ 为什么只需前置声明：TSoftClassPtr 内部存的是资产路径字符串，不需要目标类型的 sizeof
class UUserWidget;

/**  */
// 声明为蓝图可见的结构体；★ 交互 UI 是蓝图写的，要能读它
// ★ 没有 Const —— 交互选项是可写的数据，不是只读资产
USTRUCT(BlueprintType)
// 单个「交互选项」；描述「这里能做什么」所需的全部信息
// ★ 本组最重的纯数据结构：5 种成员类型 + 3 个运算符重载
// ★ 没有 LYRAGAME_API —— 只在 LyraGame 模块内流转
struct FInteractionOption
{
	// UHT 生成的样板代码；★ 必须是结构体里第一件事，负责静态结构信息与七个属性注册
	GENERATED_BODY()

public:
	/** 可交互的目标对象 */
	// 只给蓝图读写；★ 注意这里**没有** EditAnywhere —— 只能运行时由 C++ 填
	// ★ TScriptInterface 同时持有「UObject 指针」+「接口指针」：
	//    接口不是 UObject，GC 看不到；必须再存一个 UObject 让 GC 追踪生命周期
	UPROPERTY(BlueprintReadWrite)
	TScriptInterface<IInteractableTarget> InteractableTarget;

	/** 交互可能返回的主文本 */
	// 有 EditAnywhere —— 文本要策划在细节面板里配
	// ★ FText 不是 FString：交互提示文字必须能随语言切换
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Text;

	/** 交互可能返回的副文本 */
	// 说明符与上面 Text 逐字相同（源项目两处一致）
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText SubText;

	// 交互方式（下面列出两条互斥路径，「或者」的关系）
	//--------------------------------------------------------------

	// 1）往角色（Avatar）身上放一个技能，玩家执行交互时激活它

	/** 玩家靠近可交互物时，授予角色的技能 */
	// ★ BlueprintReadOnly 而不是 ReadWrite：策划可选技能类，但运行时蓝图不该改
	// ★ 用 TSubclassOf（硬类引用）而不是 TSoftClassPtr：授予时要实例化，必须立即加载
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> InteractionAbilityToGrant;

	// — 或者 —

	// 2）让被交互的对象自己带技能系统和交互技能，改为激活它那个技能

	/** 目标身上的技能系统；需要时用于 TargetInteractionHandle 与发送事件 */
	// ★ 只有 BlueprintReadOnly，没有 EditAnywhere —— 运行时注入，策划不该手填
	// ★ 用 TObjectPtr（硬对象引用）：ASC 是运行时已存在的对象，直接指即可
	// ★ 默认 = nullptr：路径 1 时这个字段就是空的
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UAbilitySystemComponent> TargetAbilitySystem = nullptr;

	/** 为该选项在对象上激活的技能规格 */
	// ★ 用值类型句柄而不是指针：句柄本身就是「编号」，不持有对象
	// ★ 为什么光有技能类不够：同一技能类可被授予多次，需要用句柄定位到具体那一次
	// ★ 没有行内初始值：值类型默认构造即为无效句柄
	UPROPERTY(BlueprintReadOnly)
	FGameplayAbilitySpecHandle TargetInteractionAbilityHandle;

	// 界面部分
	//--------------------------------------------------------------

	/** 这一类交互要显示的控件 */
	// ★ 用 TSoftClassPtr（软类引用）而不是 TSubclassOf：UI 资产可能很大，
	//    交互选项一多就会爆内存 → 推迟到真正要显示时才加载（LoadSynchronous / AsyncLoad）
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftClassPtr<UUserWidget> InteractionWidgetClass;

	//--------------------------------------------------------------
	// ★ 注意上面这条分隔线比第 42 / 63 行那两条短（源项目原文，照抄不改长度）

// 第二个 public: 段；下面三个是运算符重载
// ★ 对 struct 而言这行冗余（默认就是 public），源项目写了两次 public:，
//   目的是把「数据字段区」与「运算符区」视觉分开
public:
	// 相等比较：七个字段逐个比对，用 && 串联
	// ★ 第 78 行（operator== 的第二行）Grant&& 的 && 前**没有空格** ——
	//   源项目原文如此，其余六行的 && 前都有空格，不要顺手补
	// ★ 第 82 / 83 行 FText 用 IdenticalTo 而不是 ==，见下方「本段新元素」
	FORCEINLINE bool operator==(const FInteractionOption& Other) const
	{
		return InteractableTarget == Other.InteractableTarget &&
			InteractionAbilityToGrant == Other.InteractionAbilityToGrant&&
			TargetAbilitySystem == Other.TargetAbilitySystem &&
			TargetInteractionAbilityHandle == Other.TargetInteractionAbilityHandle &&
			InteractionWidgetClass == Other.InteractionWidgetClass &&
			Text.IdenticalTo(Other.Text) &&
			SubText.IdenticalTo(Other.SubText);
	}

	// 不等比较：直接复用 operator== 再取反，不重复写七个字段
	// ★ 写 operator==(Other) 而不是 *this == Other：显式调用避免再次进入运算符重载
	FORCEINLINE bool operator!=(const FInteractionOption& Other) const
	{
		return !operator==(Other);
	}

	// 小于比较：只比接口指针，供排序 / 去重使用
	// ★ 只比 InteractableTarget.GetInterface()，其余六个字段完全不参与
	// ★ 为什么需要它：没有 < 则不能放进需要严格弱序的容器（TArray::Sort / TSet）
	FORCEINLINE bool operator<(const FInteractionOption& Other) const
	{
		return InteractableTarget.GetInterface() < Other.InteractableTarget.GetInterface();
	}
};
```

---

## 本段新元素

### ① `TScriptInterface<IInteractableTarget>`（第 40 行）

```cpp
UPROPERTY(BlueprintReadWrite)
TScriptInterface<IInteractableTarget> InteractableTarget;
```

```text
★ 全工程第一次出现 TScriptInterface

它是什么：
├─ 一个「二元组」，同时持有两个指针：
│   ├─ UObject* —— 谁实现了这个接口（让 GC 能追踪生命周期）
│   └─ void*    —— 接口本体指针（用来调接口方法）
└─ 为什么必须两个：
    接口本身不是 UObject，GC 完全看不到它。
    如果只存接口指针，对象被 GC 回收后你就拿着一个野指针。
    UE 的解法：再存一个 UObject 指针，GC 通过它追踪，回收时把接口指针一起置空。

模板参数为什么写 I 前缀：
├─ ★ 必须是「接口本体」ILyraXxx / IInteractableTarget
├─ 不能写 U 壳（UInteractableTarget）—— 那不是真类型
└─ 与 15 号 Cast<I...> 的规则完全相同

里面有什么（本文件用到两个）：
├─ GetObject()    取 UObject*（第 77 行的 operator== 隐式用到比较）
└─ GetInterface() 取接口指针（第 95 / 125 行 operator< 显式调用）
    另有：SetObject / SetInterface / operator bool / operator->

怎么赋值：
    FInteractionOption Option;
    Option.InteractableTarget.SetObject(TargetActor);
    Option.InteractableTarget.SetInterface(Cast<IInteractableTarget>(TargetActor));

怎么取用：
    if (Option.InteractableTarget)
    {
        UObject* Obj = Option.InteractableTarget.GetObject();
        IInteractableTarget* Target = Cast<IInteractableTarget>(Obj);
        Target->GatherInteractionOptions(...);
    }

★ 第 17 行只写了 class IInteractableTarget; 前置声明就够 ——
  TScriptInterface<T> 只要求 T 是个接口类型名，不需要 sizeof。
```

### ② `TSubclassOf` vs `TSoftClassPtr` vs `TObjectPtr`（第 62 / 73 / 89 行）

```text
★ 三种「引用别人」的方式，在同一文件里对比出现 —— 这是本文件的精华

| 写法 | 第几行 | 语义 | 加载时机 | GC | 为什么这里用它 |
|---|---|---|---|---|---|
| TSubclassOf<UGameplayAbility> | 62 | 硬类引用 | 同时加载 | 强引用 | 授予技能时要实例化，必须立即有类 |
| TObjectPtr<UAbilitySystemComponent> | 73 | 硬对象引用 | 对象已存在 | 强引用 | ASC 是运行时已存在的组件，直接指 |
| TSoftClassPtr<UUserWidget> | 89 | 软类引用 | 用时才加载 | 不追踪 | UI 资产可能很大，选项一多会爆内存 |

TSoftClassPtr 用法：
├─ 同步加载（会卡一帧，适合打开菜单时）：
│   UClass* WidgetClass = InteractionWidgetClass.LoadSynchronous();
└─ 异步加载（不卡，适合提前预取）：
    InteractionWidgetClass.LoadAsync(FLoadSoftObjectPathAsyncDelegate::CreateLambda(...));

★ 最容易犯的错：把 UI 也写成 TSubclassOf
  → 每次交互选项构造时都会加载控件类，一屏十个选项就卡一次
```

### ③ `FGameplayAbilitySpecHandle` 为什么不用指针（第 80 行）

```cpp
UPROPERTY(BlueprintReadOnly)
FGameplayAbilitySpecHandle TargetInteractionAbilityHandle;
```

```text
它是什么：
├─ 一个只含 int32 Handle 的极小结构体（值语义，sizeof ≈ 4 字节）
└─ 提供 IsValid() 判断句柄是否有效

为什么需要它（为什么光有技能类不够）：
├─ 同一个技能类可以被「授予多次」——比如双持武器各一份
├─ 光有 TSubclassOf<UGameplayAbility> 只知道「哪个技能」
└─ 要精确激活「具体那一次授予」的实例，必须用句柄

典型用法：
    Option.TargetAbilitySystem->TryActivateAbility(Option.TargetInteractionAbilityHandle);

为什么不用指针：
├─ 句柄本身就是「编号」，不持有对象，没有生命周期问题
├─ 值语义 → 可安全地放进 TArray、按值传参、拷贝
└─ 与 12 号的 FGameplayMessageListenerHandle 同款设计思路

★ 没有行内初始值 = nullptr 之类：
  值类型默认构造即为「无效句柄」（Handle == INDEX_NONE）
```

### ④ UPROPERTY 说明符的六种组合（第 39 / 45 / 50 / 61 / 72 / 79 / 88 行）

```text
| 行 | 说明符 | 为什么这样配 |
|---|---|---|
| 39 | BlueprintReadWrite | 只能运行时由 C++ 填，编辑器不该手填（目标对象是代码找出来的） |
| 45 | EditAnywhere, BlueprintReadWrite | 文本要策划在细节面板里配 |
| 50 | EditAnywhere, BlueprintReadWrite | 同上（副文本） |
| 61 | EditAnywhere, BlueprintReadOnly | 技能类策划可选，但运行时蓝图不该改 |
| 72 | BlueprintReadOnly | ASC 是运行时注入的 |
| 79 | BlueprintReadOnly | 句柄是运行时产生的 |
| 88 | EditAnywhere, BlueprintReadWrite | 控件类策划可选可改 |

★ 全部**没有 Category** ——
  对比 16 号 UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Actor)
  本文件七处一个 Category 都没有，源项目原文如此
```

### ⑤ `FText::IdenticalTo` 而不是 `==`（第 109 / 110 行）

```cpp
Text.IdenticalTo(Other.Text) &&
SubText.IdenticalTo(Other.SubText);
```

```text
★ 这是本文件最容易写错的一处

FText 的 == 比较什么：
├─ 比的是「显示出来的文字是否相同」
├─ 中文版 "打开宝箱" 与 英文版 "Open Chest" —— 它们是同一句话的两种翻译
├─ 如果用 ==，这两个 FText 在某些情况下会被判「相等」
└─ 后果：不同语言的交互选项被误判为同一个 → 去重时丢数据

IdenticalTo 比较什么：
├─ 比底层数据是否完全一致：命名空间 + 键 + 参数
├─ 更严格，语言不同就一定不相等
└─ 判断「两个交互选项是不是同一个」必须用它

★ 另外还有 EqualTo：它比 == 更宽松（忽略大小写等差异），
  本文件没用，用的是最严格的 IdenticalTo。
```

### ⑥ 三个 `FORCEINLINE` 运算符重载（第 102 / 115 / 123 行）

```text
★ 全工程第一次写运算符重载

FORCEINLINE 是什么：
├─ 强制内联 —— 编译器把函数体直接展开到调用点，省掉函数调用开销
├─ 为什么这里需要：这些比较在排序 / 去重里会被频繁调用（可能几十万次）
└─ 对比普通成员函数：不加也能编过，但性能差一截

operator==（第 102~111 行）：
├─ 七个字段逐个比，用 && 串联
├─ 顺序：InteractableTarget → InteractionAbilityToGrant → TargetAbilitySystem
│         → TargetInteractionAbilityHandle → InteractionWidgetClass
│         → Text → SubText
└─ 短路特性：第一个字段不等就直接返回 false，后面的不执行

operator!=（第 115~118 行）：
├─ 函数体只有一句：return !operator==(Other);
├─ ★ 为什么不重复写七个字段：两处逻辑容易不一致，维护成本高
└─ ★ 为什么写 operator==(Other) 而不是 *this == Other：
    显式调用函数，避免再次进入运算符重载（虽然这里不会无限递归，但更清晰）

operator<（第 123~126 行）：
├─ 只比 InteractableTarget.GetInterface()，其余六个字段完全不参与
├─ ★ 为什么需要它：没有 < 则 FInteractionOption 不能放进 TArray::Sort / TSet
├─ ★ 为什么只比接口指针：同一个目标的不同交互选项应该聚在一起排序
└─ 比的是「指针地址大小」不是「逻辑顺序」——
    只为满足容器的「严格弱序」要求，结果本身没有业务含义
```

### ⑦ 第二个 `public:`（第 97 行）

```cpp
	//--------------------------------------------------------------

// 第二个 public: 段；下面三个是运算符重载
public:
	FORCEINLINE bool operator==(...)
```

```text
├─ struct 默认成员就是 public，这行和第 34 行都是冗余的
├─ 但源项目写了两次 —— 目的是把「数据字段区」与「运算符区」视觉分开
├─ 对比 14 号：只有一个冗余 public:
└─ ★ 照抄两个，不要「顺手删掉冗余的那个」
```

### ⑧ `Other.InteractionAbilityToGrant&&` 缺空格（第 105 行）

```cpp
InteractionAbilityToGrant == Other.InteractionAbilityToGrant&&
```

```text
★ 源项目原文就是 `Grant&&` —— && 前**没有空格**

├─ 这不是我打字错误，是 Epic 代码里的真实写法
├─ 其余六行（104/106/107/108/109/110）的 && 前都有一个空格
├─ 铁律：源项目细节原样保留
└─ ★ 验证方法：剔注释后逐字比对，补了空格会出现 1 条差异
```

### ⑨ `/**  */` 空块注释（第 22 行）

```cpp
/**  */
USTRUCT(BlueprintType)
struct FInteractionOption
```

```text
├─ 星号之间只有两个空格，没有任何内容
├─ 源项目这里本来该写结构体说明，但 Epic 留空了
├─ 铁律：源项目细节原样保留，不补内容、不删这行
└─ 对比 12 号 /** Represents one verb message */：那个有内容
```

### ⑩ 三条分隔线的长度不一样（第 42 / 63 / 91 行）

```text
├─ 第 42 行：//--------------------------------------------------------------（62 个减号）
├─ 第 63 行：//--------------------------------------------------------------（62 个减号）
└─ 第 91 行：//--------------------------------------------------------------（更短）

★ 第三条比前两条短 —— 源项目原文如此，照抄不改长度
★ 纯符号不是英文，不翻译
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | 新建了 `Source\LyraGame\Interaction\` |
| 行数 | 代码 82 行 / 含注释 127 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 22 行 | `/**  */` —— **空块注释，两个空格**，不补内容 |
| 第 25 行 | `USTRUCT(BlueprintType)` —— 没有 Const |
| 第 34 / 97 行 | **两个** `public:` |
| 字段数 | **7 个** |
| 第 40 行 | `TScriptInterface<IInteractableTarget>` —— **I 前缀不是 U** |
| 第 39 行 | `UPROPERTY(BlueprintReadWrite)` —— **没有 EditAnywhere** |
| 第 45 / 50 / 88 行 | `UPROPERTY(EditAnywhere, BlueprintReadWrite)` |
| 第 61 行 | `UPROPERTY(EditAnywhere, BlueprintReadOnly)` —— **ReadOnly** |
| 第 72 / 79 行 | `UPROPERTY(BlueprintReadOnly)` |
| Category | 七处 `UPROPERTY` **全都没有 Category** |
| 第 62 行 | `TSubclassOf<UGameplayAbility>` —— **硬类引用** |
| 第 73 行 | `TObjectPtr<UAbilitySystemComponent> TargetAbilitySystem = nullptr;` |
| 第 80 行 | `FGameplayAbilitySpecHandle` —— **值类型，无初始值** |
| 第 89 行 | `TSoftClassPtr<UUserWidget>` —— **软类引用** |
| 第 105 行 | `InteractionAbilityToGrant&&` —— **&& 前无空格** |
| 第 109 / 110 行 | `Text.IdenticalTo(...)` —— **IdenticalTo 不是 ==** |
| 第 102 / 115 / 123 行 | 三个 `FORCEINLINE` |
| 第 117 行 | `return !operator==(Other);` —— **不是 `*this == Other`** |
| 第 125 行 | `InteractableTarget.GetInterface() < ...` —— **只比接口指针** |
| 分隔线 | 第 42 / 63 行长，第 91 行**短** |
| 第 127 行 | `};` 结构体收尾**带分号** |

---

## 各字段怎么被填（运行时数据流）

```text
场景：玩家走到一个宝箱前

① 交互系统每帧扫附近的可交互物
   └─ 对每个实现 IInteractableTarget 的 Actor 调 GatherInteractionOptions()
      往 TArray<FInteractionOption> 里填数据

② 填出来的一个 Option 长这样：
   ┌──────────────────────────────────────────────┐
   │ InteractableTarget     = 宝箱 Actor           │ ← C++ 填（SetObject+SetInterface）
   │ Text                   = "打开宝箱"           │ ← 蓝图 / 数据表配
   │ SubText                = "里面好像有东西"     │ ← 蓝图 / 数据表配
   │ InteractionAbilityToGrant = GA_OpenChest      │ ← 路径 1：策划配
   │ TargetAbilitySystem    = nullptr              │ ← 路径 1 时留空
   │ TargetInteractionAbilityHandle = 无效句柄     │ ← 路径 1 时留空
   │ InteractionWidgetClass = WBP_InteractPrompt   │ ← 策划配
   └──────────────────────────────────────────────┘

③ UI 拿到 Option，用 Text / SubText / InteractionWidgetClass 画提示

④ 玩家按 E：
   ├─ 路径 1：角色 ASC 授予 GA_OpenChest，再 TryActivateAbility
   └─ 路径 2：直接 TargetAbilitySystem->TryActivateAbility(TargetInteractionAbilityHandle)

⑤ 比较 / 排序：
   ├─ 去重时调 operator==（判断是否同一个选项）
   └─ 排序时调 operator<（同一个目标的选项聚在一起）
```

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\InteractionOption.h:1-82`（全 82 行实查）
- `TScriptInterface`：`CoreUObject\Public\UObject\ScriptInterface.h`
- `TSubclassOf` / `TSoftClassPtr`：`CoreUObject\Public\Templates\SubclassOf.h` / `CoreUObject\Public\UObject\SoftObjectPtr.h`
- `UGameplayAbility` / `UAbilitySystemComponent` / `FGameplayAbilitySpecHandle`：`GameplayAbilities\Public\Abilities\GameplayAbility.h`
- `FText::IdenticalTo`：`Core\Public\Internationalization\Text.h`
- `FORCEINLINE`：`Core\Public\Misc\Build.h`