# 01 — `AbilitySystem\Attributes\LyraAttributeSet.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraAttributeSet.h`（**61 行**）+ `.cpp`（**28 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraAttributeSet.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S10 第 1 轮 —— 新建目录 `Source\LyraGame\AbilitySystem\Attributes\`**。
> ⚠️ **全工程首次**：`UAttributeSet` 子类、`ATTRIBUTE_ACCESSORS` 宏、`DECLARE_MULTICAST_DELEGATE_SixParams`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraAttributeSet.h`（61 行代码 / 77 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入属性集基类头；UAttributeSet（本类的父类）在这里
#include "AttributeSet.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraAttributeSet.generated.h"

// 前置声明 Actor；第 42 行的委托参数
class AActor;
// 前置声明 Lyra 能力系统组件；第 60 行的返回类型
class ULyraAbilitySystemComponent;
// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;
// 前置声明 World；第 58 行的返回类型
class UWorld;
// 前置结构 GameplayEffectSpec；第 42 行的委托参数
struct FGameplayEffectSpec;


/**
 * 定义一个「属性存取器」宏：为某个属性一次性生成四个辅助函数。
 *
 * 例如 ATTRIBUTE_ACCESSORS(ULyraHealthSet, Health)
 * 会生成：
 *		static FGameplayAttribute GetHealthAttribute();
 *		float GetHealth() const;
 *		void SetHealth(float NewVal);
 *		void InitHealth(float NewVal);
 */
// 宏定义：四个 GAS 属性存取器宏拼在一起（每行末尾反斜杠续行；★ 宏体中间不能插注释行）
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/** 
 * 广播属性变化的委托；这些参数在客户端上可能为空：
 * @param EffectInstigator	本次事件的最初发起者 Actor
 * @param EffectCauser		造成变化的物理 Actor
 * @param EffectSpec		本次变化的完整 GameplayEffectSpec
 * @param EffectMagnitude	原始数值（钳制之前）
 * @param OldValue			变化前的属性值
 * @param NewValue			变化后的属性值
*/
// 声明 6 参数多播委托（参数名以注释形式保留）
DECLARE_MULTICAST_DELEGATE_SixParams(FLyraAttributeEvent, AActor* /*EffectInstigator*/, AActor* /*EffectCauser*/, const FGameplayEffectSpec* /*EffectSpec*/, float /*EffectMagnitude*/, float /*OldValue*/, float /*NewValue*/);

/**
 * ULyraAttributeSet
 *
 *	本项目的基础属性集类。
 */
// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承属性集基类；★ 带 LYRAGAME_API
class LYRAGAME_API ULyraAttributeSet : public UAttributeSet
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明
	ULyraAttributeSet();

	// 覆写：取世界（UObject 接口）
	UWorld* GetWorld() const override;

	// 取本属性集所属的 Lyra 能力系统组件
	ULyraAbilitySystemComponent* GetLyraAbilitySystemComponent() const;
};
```

---

## 二、`LyraAttributeSet.cpp`（28 行代码 / 38 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraAttributeSet.h"

// 引入 Lyra 能力系统组件头；ULyraAbilitySystemComponent 完整定义在这里
#include "AbilitySystem/LyraAbilitySystemComponent.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraAttributeSet)

// 前置声明世界类
class UWorld;


// 构造函数：空实现
ULyraAttributeSet::ULyraAttributeSet()
{
}

// 覆写 GetWorld：取外层对象的 World
UWorld* ULyraAttributeSet::GetWorld() const
{
	// 取外层对象（属性集一般挂在 ASC / 角色上）
	const UObject* Outer = GetOuter();
	// 外层对象必须存在
	check(Outer);

	// 用外层对象的 GetWorld
	return Outer->GetWorld();
}

// 取所属的 Lyra 能力系统组件（把基类结果 Cast 成本类）
ULyraAbilitySystemComponent* ULyraAttributeSet::GetLyraAbilitySystemComponent() const
{
	// GetOwningAbilitySystemComponent 给的是基类指针，再 Cast 成 ULyraAbilitySystemComponent
	return Cast<ULyraAbilitySystemComponent>(GetOwningAbilitySystemComponent());
}
```
---

## 本段新元素

### ① `UAttributeSet` 子类（`.h` 第 50 行 / `#include "AttributeSet.h"`）★

```cpp
class LYRAGAME_API ULyraAttributeSet : public UAttributeSet
```

```text
★ 全工程第一次继承 UAttributeSet（GAS 的「属性集」）

├─ 属性集是什么：一组 FGameplayAttribute 的容器（血 / 最大血 / 速度 / 伤害 ...）
├─ 它挂在 ASC 上（AddAttributeSetSubobject），GAS 通过它读写数值
├─ ★ 带 LYRAGAME_API（要导出给其它模块）
└─ ★ 本类是 02 号 CombatSet 和 03 号 HealthSet 的父类
```

### ② `ATTRIBUTE_ACCESSORS` 宏（`.h` 第 27~31 行）★ 全工程首次

```cpp
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)
```

```text
★ 一次性给某个属性生成 4 个 GAS 辅助函数（宏里 4 行用反斜杠续行）

| 宏 | 生成的函数 |
|---|---|
| `GAMEPLAYATTRIBUTE_PROPERTY_GETTER(类, 属性)` | `static FGameplayAttribute GetHealthAttribute();` |
| `GAMEPLAYATTRIBUTE_VALUE_GETTER(属性)` | `float GetHealth() const;` |
| `GAMEPLAYATTRIBUTE_VALUE_SETTER(属性)` | `void SetHealth(float NewVal);` |
| `GAMEPLAYATTRIBUTE_VALUE_INITTER(属性)` | `void InitHealth(float NewVal);` |

├─ 第 2 个实参是属性名（如 Health / MaxHealth / BaseDamage）
├─ 第 1 个实参是类名（如 ULyraHealthSet）
├─ ★ 宏体内部**不能插入注释行**（反斜杠续行的下一行必须是代码）—— 所以注释只能写在第 27 行宏名上方
└─ 用法（03 号 HealthSet）：`ATTRIBUTE_ACCESSORS(ULyraHealthSet, Health);` —— 写在类体内
```

### ③ `DECLARE_MULTICAST_DELEGATE_SixParams`（`.h` 第 42 行）★

```cpp
DECLARE_MULTICAST_DELEGATE_SixParams(FLyraAttributeEvent, AActor* /*EffectInstigator*/, AActor* /*EffectCauser*/, const FGameplayEffectSpec* /*EffectSpec*/, float /*EffectMagnitude*/, float /*OldValue*/, float /*NewValue*/);
```

```text
★ 6 参数多播委托（之前见过 OneParam / TwoParams / 无参数）

├─ 6 个参数的**名字用注释写**（`/*EffectInstigator*/` 这些）—— 因为宏里只写类型
├─ 用途：属性变化时广播（谁发起 / 谁造成 / 是哪个 Effect / 原始值 / 旧值 / 新值）
└─ ★ 全工程第一次见到 SixParams
```

### ④ `GetWorld()` 覆写（`.cpp` 第 16~22 行）★

```cpp
UWorld* ULyraAttributeSet::GetWorld() const
{
	const UObject* Outer = GetOuter();
	check(Outer);

	return Outer->GetWorld();
}
```

```text
├─ UObject::GetWorld() 的默认实现依赖 Outer 链；这里显式写一遍（更直接）
├─ GetOuter() 取外层对象（属性集挂在 ASC / 角色上）
├─ check(Outer) 断言外层非空
└─ ★ 用 Outer->GetWorld() 返回
```

### ⑤ `GetLyraAbilitySystemComponent()`（`.cpp` 第 24~27 行）

```cpp
ULyraAbilitySystemComponent* ULyraAttributeSet::GetLyraAbilitySystemComponent() const
{
	return Cast<ULyraAbilitySystemComponent>(GetOwningAbilitySystemComponent());
}
```

```text
├─ GetOwningAbilitySystemComponent() 是 UAttributeSet 基类提供的方法
├─ 返回的是基类 UAbilitySystemComponent*，所以还要 Cast 成本类
└─ ★ 与 S08 08 号 GameState 的 `GetLyraAbilitySystemComponent()` 同款命名惯例
```

### ⑥ `.h` 第 33 / 34 行**行尾有空格**（源项目原文）

```text
.h 第 33 行：`/** `       ← 行尾一个空格
.h 第 34 行：` * ... : `  ← 行尾一个空格
```

★ 注释版原样保留（照抄别「格式化」掉）。

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 新建目录 | `Source\LyraGame\AbilitySystem\Attributes\` |
| `.h` 行数 | 代码 61 行 / 含注释 77 行 |
| `.cpp` 行数 | 代码 28 行 / 含注释 38 行 |
| `.h` 第 27 行 | `#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \` —— **反斜杠续行，宏体内不插注释** |
| `.h` 第 42 行 | `DECLARE_MULTICAST_DELEGATE_SixParams(FLyraAttributeEvent, ...)` ★ 6 参数 |
| `.h` 第 50 行 | `class LYRAGAME_API ULyraAttributeSet : public UAttributeSet` |
| `.h` 第 33 / 34 行 | 行尾各有**一个空格**（源项目原文） |
| `.cpp` 第 16~22 行 | `GetWorld()` 覆写：`GetOuter()` + `check` + `Outer->GetWorld()` |
| `.cpp` 第 26 行 | `Cast<ULyraAbilitySystemComponent>(GetOwningAbilitySystemComponent())` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraAttributeSet.h:1-61`
- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraAttributeSet.cpp:1-28`
- `UAttributeSet`：`AttributeSet.h`
- `ULyraAbilitySystemComponent`：**S10 第 14 轮才建**（`.cpp` 第 5 行无条件 include → 现在编不过）