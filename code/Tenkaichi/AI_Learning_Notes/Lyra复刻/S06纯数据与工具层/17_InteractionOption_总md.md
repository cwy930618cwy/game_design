# 17 — `Interaction\InteractionOption.h` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Interaction\InteractionOption.h`（**82 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Interaction\InteractionOption.h`
> **⚠️ S06 第 17 个文件**，组⑤ 交互系统接口第 1 轮 —— **本组最重的纯数据结构**。
> **⚠️ 本轮要新建目录**：`Source\LyraGame\Interaction\`（一级）。
> ✅ **本轮可独立编译**：`GameplayAbilities` 模块已在 `Build.cs` 声明。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：这是**交互菜单上的一行字**——告诉 UI「这里能做什么、显示什么文字、用哪套技能、配哪个控件」。

```text
玩家走到一个箱子前，屏幕上浮出一行提示：
┌──────────────────────────────┐
│  [E] 打开宝箱                │   ← Text = "打开宝箱"
│       里面好像有东西          │   ← SubText = "里面好像有东西"
└──────────────────────────────┘

这一行字背后就是一个 FInteractionOption：
├─ InteractableTarget         → 这个箱子（TScriptInterface，实现 IInteractableTarget）
├─ Text / SubText             → 两行文字
├─ InteractionAbilityToGrant  → 按 E 时给角色授予的技能（路径 1）
│    或者
├─ TargetAbilitySystem + TargetInteractionAbilityHandle → 箱子自己身上的技能（路径 2）
└─ InteractionWidgetClass     → 这行提示用什么控件画
```

**两条互斥的「怎么触发技能」路径**（源项目注释明说 `// - OR -`）：

| 路径 | 字段 | 适用场景 |
|---|---|---|
| **1）给角色授予技能** | `InteractionAbilityToGrant`（`TSubclassOf<UGameplayAbility>`） | 交互逻辑在**玩家**身上，如「开门」 |
| **2）用目标自己的技能** | `TargetAbilitySystem` + `TargetInteractionAbilityHandle` | 交互逻辑在**物体**身上，如「炮塔自我充能」 |

---

## 二、九个设计要点

### ① 五种成员类型同时出现（本文件最重的体现）

```text
82 行里塞了 5 种完全不同的 UPROPERTY 类型：

| 字段 | 类型 | 是什么 |
|---|---|---|
| InteractableTarget | TScriptInterface<IInteractableTarget> | 接口指针（UObject + 接口双持有） |
| Text / SubText | FText | 本地化文本 |
| InteractionAbilityToGrant | TSubclassOf<UGameplayAbility> | 类引用（软引用） |
| TargetAbilitySystem | TObjectPtr<UAbilitySystemComponent> | 对象强引用（GC 追踪） |
| TargetInteractionAbilityHandle | FGameplayAbilitySpecHandle | 值类型句柄 |
| InteractionWidgetClass | TSoftClassPtr<UUserWidget> | 软类引用（延迟加载） |

★ 前 16 个文件没有一个同时出现这么多种
```

### ② `TScriptInterface<IInteractableTarget>`（第 40 行）

```cpp
UPROPERTY(BlueprintReadWrite)
TScriptInterface<IInteractableTarget> InteractableTarget;
```

```text
★ 全工程第一次出现 TScriptInterface

├─ 它是什么：同时持有「UObject 指针」+「接口指针」的二元组
│   为什么要两个：接口本身不是 UObject，GC 看不到它；
│                 必须再存一个 UObject 让 GC 追踪生命周期
├─ 为什么模板参数写 IInteractableTarget（I 前缀）：
│   ★ 与 15 号 Cast<I...> 同理 —— 要用「接口本体」不是「U 壳」
├─ 怎么用：
│   if (Option.InteractableTarget)
│   {
│       IInteractableTarget* Target = Cast<IInteractableTarget>(Option.InteractableTarget.GetObject());
│   }
├─ 赋值方式：InteractableTarget.SetObject(SomeActor);
│           InteractableTarget.SetInterface(Cast<IInteractableTarget>(SomeActor));
└─ ★ 第 14 行只写了 class IInteractableTarget; 前置声明
```

### ③ `TSubclassOf` vs `TSoftClassPtr` vs `TObjectPtr`（第 62 / 73 / 89 行）

```text
★ 三种「引用别人」的方式在同一文件里对比出现：

| 写法 | 第几行 | 语义 | 加载时机 | GC |
|---|---|---|---|---|
| TSubclassOf<UGameplayAbility> | 62 | 硬类引用 | 同时加载 | 强引用 |
| TObjectPtr<UAbilitySystemComponent> | 73 | 硬对象引用 | 已存在 | 强引用 |
| TSoftClassPtr<UUserWidget> | 89 | 软类引用 | 用时才加载 | 不追踪 |

├─ 为什么技能用 TSubclassOf：技能是授予时要实例化的类，必须硬引用
├─ 为什么 ASC 用 TObjectPtr：运行时已存在的对象，直接指
├─ 为什么控件用 TSoftClassPtr：UI 资产可能很大，交互选项一多就爆内存，
│   因此推迟到真正要显示时才加载
└─ ★ TSoftClassPtr 用法：Class.LoadSynchronous() 或 AsyncLoad
```

### ④ `FGameplayAbilitySpecHandle` 值类型（第 80 行）

```cpp
UPROPERTY(BlueprintReadOnly)
FGameplayAbilitySpecHandle TargetInteractionAbilityHandle;
```

```text
├─ 它是什么：一个只含 int32 Handle 的极小结构体（值语义）
├─ 为什么不用指针：句柄本身就是「编号」，不持有对象
├─ 为什么需要它：路径 2 里，要精确指定「激活目标身上的哪个技能实例」
│   （同一个技能可能被授予多次，光有类不够）
├─ 用法：AbilitySystem->TryActivateAbility(TargetInteractionAbilityHandle)
└─ ★ 它是 USTRUCT 但**没有** UPROPERTY 以外的标记，可直接按值存
```

### ⑤ `UPROPERTY` 说明符的六种组合（第 39 / 45 / 50 / 61 / 72 / 79 / 88 行）

```text
| 行 | 说明符 | 为什么 |
|---|---|---|
| 39 | BlueprintReadWrite（无 EditAnywhere） | 只能运行时由 C++ 填，编辑器不该手填 |
| 45/50/88 | EditAnywhere, BlueprintReadWrite | 文本与控件要策划在细节面板里配 |
| 61 | EditAnywhere, BlueprintReadOnly | 技能类策划可选，但运行时不该被蓝图改 |
| 72/79 | BlueprintReadOnly | ASC 与句柄都是运行时注入的 |
| 88 | EditAnywhere, BlueprintReadWrite | 控件类策划可选可改 |
| — | — | — |

★ 全部**没有 Category**（与 14 号一样，与 16 号的 Category=Actor 不同）
```

### ⑥ 两个 `public:` 段（第 34 / 97 行）

```cpp
public:
    ... 七个字段 ...
public:                        // ← 第 72 行，又一次 public:
    FORCEINLINE bool operator==(...)
```

```text
├─ struct 默认 public，这两行都是冗余的
├─ 但源项目写了两次 —— 第二处把「运算符重载区」与「数据字段区」视觉分开
├─ 对比 14 号：只有一个冗余 public:
└─ ★ 照抄两个
```

### ⑦ 三个 `FORCEINLINE` 运算符重载（第 102 / 115 / 123 行）

```cpp
FORCEINLINE bool operator==(const FInteractionOption& Other) const
FORCEINLINE bool operator!=(const FInteractionOption& Other) const
FORCEINLINE bool operator<(const FInteractionOption& Other) const
```

```text
★ 全工程第一次写运算符重载

├─ FORCEINLINE：强制内联，避免函数调用开销（这些比较在排序里会频繁调）
├─ operator==：七个字段逐个比，用 && 串联
├─ operator!=：直接 !operator==(Other)，不重复写七个字段
├─ operator<：只比接口指针，供 TArray::Sort / TSet 使用
│   ★ 注意只比 InteractableTarget.GetInterface()，其余字段完全不参与
└─ 为什么需要 <：没有它 FInteractionOption 不能放进需要排序的容器
```

### ⑧ `FText::IdenticalTo` 而不是 `==`（第 109 / 110 行）

```cpp
Text.IdenticalTo(Other.Text) &&
SubText.IdenticalTo(Other.SubText);
```

```text
├─ ★ FText 的 == 比较的是「显示出来的文字是否相同」
│   （不同语言的翻译文本，== 可能返回 true，因为它们「是同一句话」）
├─ IdenticalTo 比较的是「底层数据是否完全一致」
│   包括命名空间、键、参数，更严格
├─ 为什么 operator== 要用 IdenticalTo：
│   判断「两个交互选项是不是同一个」，必须比底层数据，不能只看译文
└─ ★ 这是 FText 使用的关键细节，容易写错成 ==
```

### ⑨ `Other.InteractionAbilityToGrant&&` 缺空格（第 105 行）

```cpp
InteractionAbilityToGrant == Other.InteractionAbilityToGrant&&
```

```text
★ 源项目原文就是 `Grant&&` —— && 前**没有空格**

├─ 这不是笔误，是源项目的真实写法（Epic 代码里偶有这种）
├─ 铁律：源项目细节原样保留
├─ 其余六行的 && 都在行尾带一个空格
└─ ★ 敲的时候别「顺手补个空格」，否则比对会出现差异
```

---

## 三、内部结构全景

```text
InteractionOption.h（82 行代码 / 127 行含注释）
├─ 版权注释（1）
├─ #pragma once（4）
├─ #include "CoreMinimal.h"（7）
├─ #include "Abilities/GameplayAbility.h"（10）★ GameplayAbilities 模块
├─ #include "InteractionOption.generated.h"（12）★ 必须最后
├─ class IInteractableTarget;（17）★ I 前缀接口本体
├─ class UUserWidget;（20）
├─ /**  */（22）★ 空块注释，源项目原文
├─ USTRUCT(BlueprintType)（25）
├─ struct FInteractionOption（29）
│  ├─ GENERATED_BODY()（32）
│  ├─ public:（34）
│  ├─ InteractableTarget（39~40）
│  ├─ Text（45~46）
│  ├─ SubText（50~51）
│  ├─ // 交互方式 分隔线（53~54）
│  ├─ // 1）路径一说明（56）
│  ├─ InteractionAbilityToGrant（61~62）
│  ├─ // — 或者 —（64）
│  ├─ // 2）路径二说明（66）
│  ├─ TargetAbilitySystem（72~73）
│  ├─ TargetInteractionAbilityHandle（79~80）
│  ├─ // 界面部分（82~83）
│  ├─ InteractionWidgetClass（88~89）
│  ├─ //--- 较短的分隔线（91~92）
│  ├─ public:（97）
│  ├─ operator==（102~111）
│  ├─ operator!=（115~118）
│  └─ operator<（123~126）
└─ };（127）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `CoreMinimal.h` | `FText`、`TSubclassOf`、`TSoftClassPtr`、`TScriptInterface` | 引擎 | ✅ |
| `UGameplayAbility` | `TSubclassOf` 模板参数 | `Abilities/GameplayAbility.h` | ✅ |
| `FGameplayAbilitySpecHandle` | 成员类型 | 同上 | ✅ |
| `UAbilitySystemComponent` | `TObjectPtr` 模板参数 | 同上 | ✅ |
| `IInteractableTarget` | `TScriptInterface` 模板参数 | **本组第 19 轮才建** | ⚠️ 前置声明够 |
| `UUserWidget` | `TSoftClassPtr` 模板参数 | 引擎 UMG | ⚠️ 前置声明够 |

> ⚠️ **`IInteractableTarget` 要到第 19 轮才存在** —— 但本文件只用前置声明 + `TScriptInterface` 模板参数，
> `TScriptInterface<T>` 只要求 T 是接口类型名，不需要完整定义，**本文件仍可独立编译**。
> ✅ 组⑤ 内部依赖：17 ← 19、20（19/20 都会 include 本文件）。

---

## 五、怎么教（推进节奏）

1. 本轮只教 `.h` 一个文件（**没有 `.cpp`**）：总 md + 复制文件 md + 1 个 json。
2. ⚠️ **先建目录** `Source\LyraGame\Interaction\`。
3. ⚠️ **第 18 行 `/**  */` 是空块注释**（两个空格），源项目原文，照抄不删。
4. ⚠️ **两个 `public:`**（第 27 / 72 行），都是冗余但源项目有。
5. ⚠️ **第 78 行 `Grant&&` 缺空格** —— 不要顺手补。
6. ⚠️ **`FText` 用 `IdenticalTo` 不是 `==`**。
7. ⚠️ 源项目英文注释全部已译中文，零英文残留。
8. 敲完说「下一步」→ 剔注释逐字比对 → 通过才发 18 `Interaction\InteractionQuery.h`（28 行）。

---

## 六、本文件在项目里的位置

```text
现在：一个装交互信息的空壳
往后：
├─ 第 18 轮 InteractionQuery 用它（查询结果里装一堆 FInteractionOption）
├─ 第 19 轮 IInteractableTarget 的 GatherInteractionOptions 往容器里填它
├─ 第 20 轮 IInteractionInstigator 决定「选哪一个选项」
└─ S16 交互子系统：把选中的选项变成一次 GrantAbility / TryActivateAbility

组⑤ 依赖链（17 → 18 → 19 → 20 → 21）：
  17 FInteractionOption（数据）  ← 本轮
   ↓
  18 FInteractionQuery（查询参数 + 结果）
   ↓
  19 IInteractableTarget（我是可交互物）
   ↓
  20 IInteractionInstigator（我能决定交互哪个）
   ↓
  21 FLyraInteractionDurationMessage（长按交互的消息）
```

---

**下一步**：第 18 轮 `Source\LyraGame\Interaction\InteractionQuery.h`（28 行，`FInteractionQuery` + `FInteractionQueryResults` 两个 USTRUCT）。