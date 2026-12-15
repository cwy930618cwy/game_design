# 09 — `LyraVerbMessage.h` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessage.h`（**39 行**，**无 `.cpp`**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Messages\LyraVerbMessage.h`
> **用法**：照着下面代码逐行敲。**注释在每行上方，敲的时候整行 `//` 都不要抄**（英文块注释要保留，中文说明写在它上方）。
> ⚠️ **先新建目录 `Source\LyraGame\Messages\`。**
> ⚠️ **第 38 行 `LYRAGAME_API` 在函数返回类型前面**，不在结构体名前面。

---

## 一、`LyraVerbMessage.h`（39 行代码 / 61 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型；FString、double 等都在这里
#include "CoreMinimal.h"
// 引入 GameplayTags 的标签容器；FGameplayTag 与 FGameplayTagContainer 在这里
#include "GameplayTagContainer.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraVerbMessage.generated.h"

// 一条通用消息，格式为「发起者 动词 承受者」（带上下文标签与数值）
// ★ 源项目原文英文注释已译成中文，含义同上一行
// 声明为蓝图可见的结构体；★ 注意没有 Const —— 消息是可写的流水数据，不是只读资产
USTRUCT(BlueprintType)
// 动词消息结构体；七个字段共同描述「谁 对 谁 做了什么」
struct FLyraVerbMessage
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 动词标签；如 Lyra.Verb.Kill / Lyra.Verb.Heal / Lyra.Verb.Pickup
	// 蓝图可读写，归到 Gameplay 分组
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTag Verb;

	// 发起者；用 UObject 而不是 AActor，这样能力实例 / 子系统也能当发起者
	// 默认 nullptr，表示未指定
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	TObjectPtr<UObject> Instigator = nullptr;

	// 承受者；同样是 UObject，最宽类型
	// 默认 nullptr
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	TObjectPtr<UObject> Target = nullptr;

	// 发起者身上的标签；如开火时身上有 Status.Burning → 附带燃烧
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTagContainer InstigatorTags;

	// 承受者身上的标签；如目标有 Status.Shielded → 伤害减免
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTagContainer TargetTags;

	// 事件本身的上下文标签；如 Context.Headshot / Context.Critical，与「谁」「对谁」无关
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTagContainer ContextTags;

	// 数值；伤害量 / 治疗量 / 拾取数量都填这里
	// ★ double 不是 float（UE5 LWC 之后的写法），默认 1.0 表示「发生了一次」
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	double Magnitude = 1.0;

	// 返回本消息的可读调试串
	// ★ LYRAGAME_API 在返回类型前面（不是结构体名前面），实现在 LyraVerbMessageHelpers.cpp:16
		// 返回本条消息的可读调试字符串
	LYRAGAME_API FString ToString() const;
};
```

---

## 本段新元素

### ① `#include "CoreMinimal.h"`（第 6 行）

```text
┌─ 是什么：引擎的「基础全家桶」头文件
├─ 里面有什么：FString / FName / TArray / TMap / int32 / uint8 / double、
│               FVector / FRotator / FTransform、UE_LOG 宏、check / ensure 等
├─ 什么时候必须 include：
│   └─ 几乎所有 .h 都写它（除了纯宏文件如 01 号 LyraCollisionChannels.h）
├─ 什么时候可以省：
│   └─ 如果已经 include 了 GameplayTagContainer.h 等更大的头，
│       CoreMinimal 的内容会被间接带进来（但显式写更清晰）
└─ 本文件为什么写：FString（ToString 返回值）、double（Magnitude）需要它
```

### ② `USTRUCT(BlueprintType)` 而不带 `Const`（第 15 行）

```text
三个文件的 USTRUCT/UCLASS 对比：

├─ 04 号：UCLASS(BlueprintType, Const, Meta = (...)) ULyraGameData
│          全局数据资产，只读
├─ 05 号：UCLASS(BlueprintType, Const, Meta = (...)) ULyraPawnData
│          Pawn 配置资产，只读
└─ 09 号：USTRUCT(BlueprintType)                  FLyraVerbMessage
           消息流水，可写 ✅
```

```text
├─ 为什么不是 UCLASS 而是 USTRUCT：
│   ├─ 消息是「值」，不是「对象」—— 按值传递、可以复制
│   ├─ 不需要 StaticClass()、不需要 GC 追踪它本身
│   └─ 放进 TArray / FastArray 做网络复制时更轻
├─ 为什么没有 Const：
│   └─ 每个接收方都可能填/改字段，只读就废了
└─ 为什么没有 EditDefaultsOnly：
    它不是资产，运行时才创建，编辑器里没有实例可编辑
```

### ③ 七个字段全部 `UPROPERTY(BlueprintReadWrite, Category=Gameplay)`（第 22~41 行）

```text
┌─ 七处逐字相同，一个说明符都没变
├─ 逐个拆：
│   ├─ BlueprintReadWrite → 蓝图能读也能写（对比数据资产用的 BlueprintReadOnly）
│   ├─ Category=Gameplay  → 细节面板分组，★ 等号两边无空格（源项目原文）
│   └─ 空括号里没有 EditAnywhere / EditDefaultsOnly → 编辑器里不给改
├─ 为什么必须标 UPROPERTY：
│   ├─ 不标 → 不进反射 → 蓝图看不到这个字段
│   ├─ 不标 → 网络复制时不会被序列化
│   └─ 不标 → GC 不追踪 TObjectPtr 成员（可能被误回收）
└─ 为什么全用同一个 Category：
    七字段是同一个语义单元，放一组最直观
```

### ④ `TObjectPtr<UObject>` + `= nullptr`（第 26 / 29 行）

```text
┌─ TObjectPtr<UObject> 是什么：
│   ├─ UE5 的「可 GC 追踪的对象指针包装」
│   ├─ 内部在编辑器构建里还带引用链信息（用于热重载与引用查看器）
│   └─ 取代 UE4 的裸 UObject*
├─ 为什么要写 = nullptr：
│   ├─ TObjectPtr 默认构造确实就是空
│   ├─ 但显式写出来，读者一眼看到「初始状态是空」
│   └─ 与 05 号 LyraPawnData.cpp 里三个 = nullptr 同款习惯
└─ 为什么用 UObject 而不是 AActor：
    消息系统是基础设施，要容纳 Actor / Component / Ability / Subsystem 等
    接收方自己 Cast，比在发送端限制类型更灵活
```

### ⑤ 三个 `FGameplayTagContainer`（第 32 / 35 / 38 行）

```text
┌─ 是什么：可装 0~N 个 FGameplayTag 的容器
├─ 里面有什么：GameplayTags（TArray<FGameplayTag>）、ParentTags（缓存）
├─ 提供：HasTag / HasAny / HasAll / AddTag / RemoveTag / IsEmpty / Num
├─ 与单个 FGameplayTag 的区别：
│   ├─ FGameplayTag       → 只能装一个标签（如 Verb）
│   └─ FGameplayTagContainer → 能装多个（如 ContextTags: 爆头 + 暴击 + 处决）
├─ 三个容器的语义分工：
│   ├─ InstigatorTags → 发起者视角（我开火时身上有燃烧）
│   ├─ TargetTags     → 承受者视角（我有护盾）
│   └─ ContextTags    → 事件自身视角（这一击是爆头）
└─ 为什么不用 TArray<FGameplayTag>：
    容器自带父子标签匹配（HasTag 会匹配所有子标签），裸数组没有
```

### ⑥ `double Magnitude = 1.0`（第 41 行）

```text
┌─ 为什么是 double 不是 float：
│   ├─ UE5 的 LWC（Large World Coordinates）改造把大量浮点迁到 double
│   ├─ 更实际的理由：这是网络复制字段，float 只有 7 位有效数字
│   └─ 伤害累加、治疗溢出、计数统计用 double 更稳
├─ 为什么默认 1.0：
│   └─ 「发生了一次」是最高频语义（击杀一次、拾取一个）
├─ ★ 字面量写法陷阱：
│   ├─ 1.0   → double，正确 ✅
│   ├─ 1.0f  → float，赋值给 double 会隐式提升（能编但不符合源项目）
│   └─ 1     → int，隐式转 double（也能编，但不是源项目写法）
└─ 对比 05 号文件的 int32 StackCount = 0：
    同样是「行内初始值」，只是类型与默认值不同
```

### ⑦ `LYRAGAME_API FString ToString() const;`（第 45 行）

```text
┌─ LYRAGAME_API 位置：函数返回类型之前
│   对比 05 号文件：class LYRAGAME_API ULyraPawnData  ← 宏在类名之前
├─ 为什么只导出函数，不导出结构体：
│   ├─ USTRUCT 没有 vtable，跨 DLL 传值不需要导出符号
│   └─ 但 ToString() 的实现编在 .cpp 里，别的模块要链它，必须导出
├─ 实现位置（实查）：
│   └─ E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageHelpers.cpp:16
│       ★ 本文件没有配对的 LyraVerbMessage.cpp
├─ const 后缀：
│   ├─ 承诺不改成员，const 对象也能调
│   └─ 实现处（Helpers.cpp:16）必须同样带 const，否则链接失败
└─ 返回 FString 而不是 const FString&：
    返回新构造的临时串，值返回最直接（NRVO 会优化掉拷贝）
```

### ⑧ `Category=Gameplay` 的等号写法（第 22 / 25 / ... / 41 行）

```text
UE 的 UPROPERTY 说明符有两种等号写法：
├─ Category=Gameplay          ← 无空格
├─ Category = "Gameplay"      ← 有空格 + 引号
└─ 两种都合法，UHT 都能解析

本文件的写法：Category=Gameplay（无空格无引号）
├─ 无引号条件：没有空格、没有特殊字符时可省引号
└─ ★ 源项目原文如此，照抄，别「统一」成带引号的形式

对比其他文件的写法：
├─ 04/05 号：Category = "Default Gameplay Effects"  ← 含空格，必须带引号
└─ 09 号：   Category=Gameplay                      ← 无空格，可省引号
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 目录 | 新建了 `Source\LyraGame\Messages\` |
| 行数 | 代码 39 行 / 含注释 61 行 |
| 文件数 | 只有 `.h`，**没有 `.cpp`** |
| 第 15 行 | `USTRUCT(BlueprintType)` —— **没有 Const** |
| 第 19 行 | `GENERATED_BODY()` 前面一个 Tab |
| 字段数 | **7 个** UPROPERTY（Verb / Instigator / Target / InstigatorTags / TargetTags / ContextTags / Magnitude） |
| 第 22 / 25 / 28 / 31 / 34 / 37 / 40 行 | 七处 `UPROPERTY(BlueprintReadWrite, Category=Gameplay)` **逐字相同** |
| 第 22 行 | `Category=Gameplay` **等号两边无空格** |
| 第 26 / 29 行 | `TObjectPtr<UObject>` + `= nullptr` |
| 第 41 行 | `double Magnitude = 1.0;` —— **double 不是 float，1.0 不是 1.0f** |
| 第 45 行 | `LYRAGAME_API FString ToString() const;` —— 宏在**返回类型前面** |
| 第 46 行 | `};` 结构体收尾**带分号** |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessage.h:1-39`（全 39 行实查）
- `FLyraVerbMessage::ToString()` 实现：`E:\ue5\LyraStarterGame\Source\LyraGame\Messages\LyraVerbMessageHelpers.cpp:16`
- `FGameplayTagContainer`：`GameplayTags\Public\GameplayTagContainer.h`
- `TObjectPtr`：`CoreUObject\Public\UObject\ObjectPtr.h`