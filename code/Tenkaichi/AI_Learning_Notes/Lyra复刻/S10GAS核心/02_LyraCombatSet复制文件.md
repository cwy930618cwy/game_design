# 02 — `AbilitySystem\Attributes\LyraCombatSet.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraCombatSet.h`（**49 行**）+ `.cpp`（**36 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraCombatSet.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S10 第 2 轮**（目录 `AbilitySystem\Attributes\` 已建）。
> ⚠️ **全工程首次**：`FGameplayAttributeData` 属性字段、`DOREPLIFETIME_CONDITION_NOTIFY`、`GAMEPLAYATTRIBUTE_REPNOTIFY`、`Meta = (AllowPrivateAccess = true)`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraCombatSet.h`（49 行代码 / 70 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入 GAS 能力系统组件头；FGameplayAttributeData / GAMEPLAYATTRIBUTE_* 宏在这里
#include "AbilitySystemComponent.h"
// 引入属性集基类头；ULyraAttributeSet（本类的父类）在这里（S10 第 1 轮已建）
#include "LyraAttributeSet.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraCombatSet.generated.h"

// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;


/**
 * ULyraCombatSet
 *
 *  定义「施加伤害或治疗」所需属性的类。
 *	属性示例：伤害、治疗、攻击力、护盾穿透等。
 */
// 声明为 UCLASS；★ BlueprintType（蓝图可当变量类型）
UCLASS(BlueprintType)
// 继承 Lyra 属性集基类；★ 没有 LYRAGAME_API
class ULyraCombatSet : public ULyraAttributeSet
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明（实现在 .cpp 第 13~17 行）
	ULyraCombatSet();

	// 生成 BaseDamage 的四个存取函数（S10 01 号定义的宏）
	ATTRIBUTE_ACCESSORS(ULyraCombatSet, BaseDamage);
	// 生成 BaseHeal 的四个存取函数
	ATTRIBUTE_ACCESSORS(ULyraCombatSet, BaseHeal);

// 访问修饰符 protected
protected:

	// 反射标记：这是复制回调
	UFUNCTION()
	// 复制回调：BaseDamage 变化时触发
	void OnRep_BaseDamage(const FGameplayAttributeData& OldValue);

	// 反射标记：这是复制回调
	UFUNCTION()
	// 复制回调：BaseHeal 变化时触发
	void OnRep_BaseHeal(const FGameplayAttributeData& OldValue);

// 访问修饰符 private
private:

	// 伤害执行里要施加的「基础伤害量」
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_BaseDamage, Category = "Lyra|Combat", Meta = (AllowPrivateAccess = true))
	// 字段本体：属性数据
	FGameplayAttributeData BaseDamage;

	// 治疗执行里要施加的「基础治疗量」
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_BaseHeal, Category = "Lyra|Combat", Meta = (AllowPrivateAccess = true))
	// 字段本体：属性数据
	FGameplayAttributeData BaseHeal;
};
```

---

## 二、`LyraCombatSet.cpp`（36 行代码 / 51 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraCombatSet.h"

// 引入属性集基类头（带 AbilitySystem/Attributes/ 前缀 —— 源项目原文）
#include "AbilitySystem/Attributes/LyraAttributeSet.h"
// 引入网络头；DOREPLIFETIME_CONDITION_NOTIFY 需要
#include "Net/UnrealNetwork.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraCombatSet)

// 前置声明生命周期属性
class FLifetimeProperty;


// 构造函数：初始化列表里把两个属性都清成 0
ULyraCombatSet::ULyraCombatSet()
	// 初始化列表 1：BaseDamage 初值 0
	: BaseDamage(0.0f)
	// 初始化列表 2：BaseHeal 初值 0
	, BaseHeal(0.0f)
{
}

// 网络复制属性登记
void ULyraCombatSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	// 先调父类
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// BaseDamage 只复制给拥有者，且每次都触发 RepNotify
	DOREPLIFETIME_CONDITION_NOTIFY(ULyraCombatSet, BaseDamage, COND_OwnerOnly, REPNOTIFY_Always);
	// BaseHeal 同上
	DOREPLIFETIME_CONDITION_NOTIFY(ULyraCombatSet, BaseHeal, COND_OwnerOnly, REPNOTIFY_Always);
}

// 复制回调：BaseDamage 变化时通知 GAS
void ULyraCombatSet::OnRep_BaseDamage(const FGameplayAttributeData& OldValue)
{
	// GAS 的标准 RepNotify 处理宏
	GAMEPLAYATTRIBUTE_REPNOTIFY(ULyraCombatSet, BaseDamage, OldValue);
}

// 复制回调：BaseHeal 变化时通知 GAS
void ULyraCombatSet::OnRep_BaseHeal(const FGameplayAttributeData& OldValue)
{
	// GAS 的标准 RepNotify 处理宏
	GAMEPLAYATTRIBUTE_REPNOTIFY(ULyraCombatSet, BaseHeal, OldValue);
}
```
---

## 本段新元素

### ① `FGameplayAttributeData` 属性字段（`.h` 第 44 / 48 行）★

```cpp
UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_BaseDamage, Category = "Lyra|Combat", Meta = (AllowPrivateAccess = true))
FGameplayAttributeData BaseDamage;
```

```text
★ 全工程第一次见到「属性字段」的写法（GAS 的属性不是 float，而是 FGameplayAttributeData）

├─ FGameplayAttributeData 里有三个值：BaseValue / CurrentValue / …
├─ 为什么用它而不是 float：GAS 要在「基础值 / 当前值」之间做修饰器运算
├─ UPROPERTY 的四个说明符：
│   ├─ `BlueprintReadOnly`：蓝图只读
│   ├─ `ReplicatedUsing = OnRep_BaseDamage`：网络复制且变化时调回调（等号两边有空格）
│   ├─ `Category = "Lyra|Combat"`：编辑器分类（带竖线：子分类）
│   └─ `Meta = (AllowPrivateAccess = true)`：允许蓝图读这个 private 字段
└─ ★ `Meta` 大写 M（与 S08 09 号的 UCLASS Meta 同款）
```

### ② `ATTRIBUTE_ACCESSORS(ULyraCombatSet, BaseDamage)`（`.h` 第 29~30 行）

```cpp
ATTRIBUTE_ACCESSORS(ULyraCombatSet, BaseDamage);
ATTRIBUTE_ACCESSORS(ULyraCombatSet, BaseHeal);
```

```text
├─ 用的是 S10 01 号定义的宏 —— 一行生成四个函数：
│   GetBaseDamageAttribute() / GetBaseDamage() / SetBaseDamage() / InitBaseDamage()
├─ ★ 注意末尾有分号（宏展开后四条语句各自带分号；宏本身末尾不带）
└─ 两个属性各调一次
```

### ③ `DOREPLIFETIME_CONDITION_NOTIFY`（`.cpp` 第 23~24 行）★ 全工程首次

```cpp
DOREPLIFETIME_CONDITION_NOTIFY(ULyraCombatSet, BaseDamage, COND_OwnerOnly, REPNOTIFY_Always);
DOREPLIFETIME_CONDITION_NOTIFY(ULyraCombatSet, BaseHeal, COND_OwnerOnly, REPNOTIFY_Always);
```

```text
★ 对比之前见过的复制宏：

| 宏 | 出现 |
|---|---|
| `DOREPLIFETIME(类, 字段)` | S07 02 / S08 05 / S08 08 / S09 01 |
| `DOREPLIFETIME_CONDITION(类, 字段, 条件)` | S08 08 / S09 01 |
| **`DOREPLIFETIME_CONDITION_NOTIFY(类, 字段, 条件, 通知方式)`** | ★ 本轮首次 |

├─ 第 3 实参 `COND_OwnerOnly`：只复制给「拥有者」（不是所有人）
├─ 第 4 实参 `REPNOTIFY_Always`：即使值没变也触发 RepNotify（GAS 标准做法）
└─ ★ **第 1 实参写的是具体类名 `ULyraCombatSet`，不是 `ThisClass`** —— 源项目原文
```

### ④ `GAMEPLAYATTRIBUTE_REPNOTIFY`（`.cpp` 第 29 / 34 行）★ 全工程首次

```cpp
void ULyraCombatSet::OnRep_BaseDamage(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ULyraCombatSet, BaseDamage, OldValue);
}
```

```text
├─ GAS 提供的标准宏：把「属性值变了」通知给 GAS（触发 OnAttributeChanged 等）
├─ 三实参：类名 / 属性名 / 旧值
└─ ★ 与 DOREPLIFETIME_CONDITION_NOTIFY 配套使用
```

### ⑤ 构造函数初始化列表给属性赋初值（`.cpp` 第 13~17 行）

```cpp
ULyraCombatSet::ULyraCombatSet()
	: BaseDamage(0.0f)
	, BaseHeal(0.0f)
{
}
```

```text
├─ 两个属性都在初始化列表里清成 0
├─ ★ 写法与 S09 01 号的 `, TeamId(INDEX_NONE)` 同款（每个成员一行）
└─ FGameplayAttributeData 能从 float 构造
```

### ⑥ 构造函数**在 .h 里没有参数**（`.h` 27 行）

```cpp
ULyraCombatSet();
```

- 对比之前很多类的 `（const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get())`
- ★ 本轮构造函数**无参数**

### ⑦ `#include "AbilitySystem/Attributes/LyraAttributeSet.h"`（`.cpp` 5 行）

- `.h` 第 6 行是 `#include "LyraAttributeSet.h"`（无前缀）
- `.cpp` 第 5 行**又 include 一次，带完整前缀** —— 源项目原文，照抄

### ⑧ `.h` 块注释 6 行（第 14~19 行）已译中文

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 49 行 / 含注释 70 行 |
| `.cpp` 行数 | 代码 36 行 / 含注释 51 行 |
| `.h` 20 行 | `UCLASS(BlueprintType)` |
| `.h` 21 行 | `class ULyraCombatSet : public ULyraAttributeSet` —— **无 LYRAGAME_API** |
| `.h` 27 行 | `ULyraCombatSet();` —— **构造函数无参数** |
| `.h` 29~30 行 | `ATTRIBUTE_ACCESSORS(ULyraCombatSet, BaseDamage);` / `BaseHeal` —— **末尾有分号** |
| `.h` 43 / 47 行 | `UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_BaseDamage, Category = "Lyra\|Combat", Meta = (AllowPrivateAccess = true))` |
| `.h` 43 行 | `ReplicatedUsing = ` 等号两边**有空格**；`Category = "Lyra\|Combat"` 带竖线 |
| `.h` 44 / 48 行 | `FGameplayAttributeData BaseDamage;` / `BaseHeal` |
| `.cpp` 13~15 行 | 初始化列表两行：`BaseDamage(0.0f)` / `BaseHeal(0.0f)` |
| `.cpp` 23~24 行 | `DOREPLIFETIME_CONDITION_NOTIFY(ULyraCombatSet, BaseDamage, COND_OwnerOnly, REPNOTIFY_Always);` —— 第 1 实参**类名** |
| `.cpp` 29 / 34 行 | `GAMEPLAYATTRIBUTE_REPNOTIFY(ULyraCombatSet, BaseDamage, OldValue);` |
| `.cpp` 5 行 | `#include "AbilitySystem/Attributes/LyraAttributeSet.h"` —— 带前缀重复 include |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraCombatSet.h:1-49`
- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraCombatSet.cpp:1-36`
- `FGameplayAttributeData` / `DOREPLIFETIME_CONDITION_NOTIFY` / `GAMEPLAYATTRIBUTE_REPNOTIFY`：`AbilitySystemComponent.h`
- `ULyraAttributeSet`：S10 第 01 轮