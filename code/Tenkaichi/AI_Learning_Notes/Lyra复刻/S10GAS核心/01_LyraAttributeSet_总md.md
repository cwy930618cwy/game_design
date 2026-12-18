# 01 — `AbilitySystem\Attributes\LyraAttributeSet.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraAttributeSet.h`（**61 行**）+ `.cpp`（**28 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraAttributeSet.h` + `.cpp`
> **⚠️ S10 第 1 轮 —— 新建目录 `Source\LyraGame\AbilitySystem\Attributes\`**。
> **⚠️ 全工程首次**：`UAttributeSet` 子类、`ATTRIBUTE_ACCESSORS` 宏、`DECLARE_MULTICAST_DELEGATE_SixParams`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**属性集的「户口本模板」** —— GAS 要管血、攻击力、速度这些数，Lyra 先立一个基类，再给一个宏能一行生成四个存取函数。

```text
ULyraAttributeSet（UAttributeSet 派生，LYRAGAME_API）
│
├─ ATTRIBUTE_ACCESSORS(类, 属性)  ← 一行生成 4 个存取函数
│     GetXxxAttribute() / GetXxx() / SetXxx() / InitXxx()
├─ FLyraAttributeEvent            ← 6 参数多播委托（属性变化时广播）
├─ GetWorld()                     ← 覆写：用 GetOuter()->GetWorld()
└─ GetLyraAbilitySystemComponent() ← Cast 出 Lyra 版 ASC
```

**它是 S10 的属性根基** —— 02 号 `ULyraCombatSet` 和 03 号 `ULyraHealthSet` 都从它派生。

---

## 二、六个要点

### ① `UAttributeSet` 子类（`.h` 50 / `#include "AttributeSet.h"`）★

```cpp
class LYRAGAME_API ULyraAttributeSet : public UAttributeSet
```

- **全工程第一次继承 `UAttributeSet`**（GAS 的属性集）
- 带 `LYRAGAME_API`
- 挂在 ASC 上（`AddAttributeSetSubobject`），GAS 通过它读写数值

### ② `ATTRIBUTE_ACCESSORS` 宏（`.h` 27~31）★ 全工程首次

```cpp
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)
```

| 宏 | 生成的函数 |
|---|---|
| `GAMEPLAYATTRIBUTE_PROPERTY_GETTER(类, 属性)` | `static FGameplayAttribute GetHealthAttribute();` |
| `GAMEPLAYATTRIBUTE_VALUE_GETTER(属性)` | `float GetHealth() const;` |
| `GAMEPLAYATTRIBUTE_VALUE_SETTER(属性)` | `void SetHealth(float NewVal);` |
| `GAMEPLAYATTRIBUTE_VALUE_INITTER(属性)` | `void InitHealth(float NewVal);` |

★ **宏体内部不能插注释行**（反斜杠续行的下一行必须是代码）→ 注释只能写在宏名上方。

### ③ `DECLARE_MULTICAST_DELEGATE_SixParams`（`.h` 42）★

```cpp
DECLARE_MULTICAST_DELEGATE_SixParams(FLyraAttributeEvent, AActor* /*EffectInstigator*/, AActor* /*EffectCauser*/, const FGameplayEffectSpec* /*EffectSpec*/, float /*EffectMagnitude*/, float /*OldValue*/, float /*NewValue*/);
```

- 6 个参数的**名字用注释写**（`/*EffectInstigator*/` 这些）

### ④ `GetWorld()` 覆写（`.cpp` 16~22）★

```cpp
const UObject* Outer = GetOuter();
check(Outer);
return Outer->GetWorld();
```

### ⑤ `GetLyraAbilitySystemComponent()`（`.cpp` 24~27）

```cpp
return Cast<ULyraAbilitySystemComponent>(GetOwningAbilitySystemComponent());
```

### ⑥ `.h` 第 33 / 34 行**行尾有空格**（源项目原文）

---

## 三、内部结构全景

```text
LyraAttributeSet.h（61 行 / 含注释 77 行）
├─ #pragma once（3）
├─ #include "AttributeSet.h"（5）
├─ #include "LyraAttributeSet.generated.h"（7）
├─ 5 个前置声明（9~13）★ UObject 用不到
├─ /** 宏说明块注释 */（16~26）★ 已译中文
├─ #define ATTRIBUTE_ACCESSORS（27~31）
├─ /** 委托说明块注释 */（33~41）★ 已译中文（33/34 行尾有空格）
├─ DECLARE_MULTICAST_DELEGATE_SixParams（42）
├─ /** 类说明块注释 */（44~48）★ 已译中文
├─ UCLASS()（49）
├─ class LYRAGAME_API ULyraAttributeSet : public UAttributeSet（50~61）
│  ├─ GENERATED_BODY()（52）
│  ├─ public:（54）构造函数（56）+ GetWorld（58）+ GetLyraAbilitySystemComponent（60）
└─ };

LyraAttributeSet.cpp（28 行 / 含注释 38 行）
├─ #include "LyraAttributeSet.h"（3）
├─ #include "AbilitySystem/LyraAbilitySystemComponent.h"（5）★ 悬空
├─ UE_INLINE_GENERATED_CPP_BY_NAME（7）
├─ class UWorld;（9）
├─ 构造函数（12~14）
├─ GetWorld（16~22）
└─ GetLyraAbilitySystemComponent（24~27）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `AttributeSet.h` | `UAttributeSet` 基类 | 引擎 GAS | ✅ |
| `AbilitySystem/LyraAbilitySystemComponent.h` | `ULyraAbilitySystemComponent` | **S10 第 14 轮** | ⚠️ **悬空** |

> ⚠️ **`.cpp` 第 5 行无条件 include → 本轮 `.cpp` 现在编不过**（等第 14 轮）。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ 先**新建目录** `Source\LyraGame\AbilitySystem\Attributes\`。
3. ⚠️ `.h` 27 行 `ATTRIBUTE_ACCESSORS` 宏 —— **反斜杠续行，宏体内不能插注释行**。
4. ⚠️ `.h` 42 行 `SixParams` 6 参数委托，参数名以 `/* */` 注释保留。
5. ⚠️ `.h` 33 / 34 行**行尾有空格**。
6. 敲完说「下一步」→ 剔注释逐字比对 → 发第 2 轮 `Attributes\LyraCombatSet.h` + `.cpp`（49 + 36 行）。

---

## 六、本文件在项目里的位置

```text
现在：属性集基类（S10 的属性根基）
往后：
├─ 02 LyraCombatSet（BaseDamage / BaseHeal）
├─ 03 LyraHealthSet（Health / MaxHealth + Meta Attribute）
└─ 14 LyraAbilitySystemComponent（本轮 `.cpp` 悬空的那个类）
```

---

**下一步**：第 2 轮 `Source\LyraGame\AbilitySystem\Attributes\LyraCombatSet.h` + `.cpp`（49 + 36 行）。