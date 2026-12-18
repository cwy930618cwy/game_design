# 02 — `AbilitySystem\Attributes\LyraCombatSet.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraCombatSet.h`（**49 行**）+ `.cpp`（**36 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraCombatSet.h` + `.cpp`
> **⚠️ S10 第 2 轮**（目录 `AbilitySystem\Attributes\` 已建）。
> **⚠️ 全工程首次**：`FGameplayAttributeData` 属性字段、`DOREPLIFETIME_CONDITION_NOTIFY`、`GAMEPLAYATTRIBUTE_REPNOTIFY`、`Meta = (AllowPrivateAccess = true)`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**战斗的「基础数值表」** —— 只有两个属性：`BaseDamage`（基础伤害）和 `BaseHeal`（基础治疗），04 / 05 号的伤害 / 治疗执行会读它们。

```text
ULyraCombatSet（ULyraAttributeSet 派生，UCLASS(BlueprintType)）
│
├─ BaseDamage : FGameplayAttributeData  （伤害执行要施加的基础伤害）
├─ BaseHeal   : FGameplayAttributeData  （治疗执行要施加的基础治疗）
│
├─ ATTRIBUTE_ACCESSORS × 2  → 每个属性 4 个存取函数
├─ OnRep_BaseDamage / OnRep_BaseHeal → GAMEPLAYATTRIBUTE_REPNOTIFY
└─ GetLifetimeReplicatedProps → DOREPLIFETIME_CONDITION_NOTIFY（COND_OwnerOnly + REPNOTIFY_Always）
```

---

## 二、八个要点

### ① `FGameplayAttributeData` 属性字段（`.h` 44 / 48）★ 全工程首次

```cpp
UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_BaseDamage, Category = "Lyra|Combat", Meta = (AllowPrivateAccess = true))
FGameplayAttributeData BaseDamage;
```

- GAS 的属性不是 `float`，而是 `FGameplayAttributeData`（里面分 BaseValue / CurrentValue）
- `ReplicatedUsing = ` 等号两边**有空格**；`Category = "Lyra|Combat"` 带竖线；**`Meta` 大写 M**
- `Meta = (AllowPrivateAccess = true)` —— 允许蓝图读 private 字段

### ② `ATTRIBUTE_ACCESSORS` 宏调用（`.h` 29~30）

```cpp
ATTRIBUTE_ACCESSORS(ULyraCombatSet, BaseDamage);
ATTRIBUTE_ACCESSORS(ULyraCombatSet, BaseHeal);
```

★ 末尾**有分号**（宏本身结尾不带分号）。

### ③ `DOREPLIFETIME_CONDITION_NOTIFY`（`.cpp` 23~24）★ 全工程首次

```cpp
DOREPLIFETIME_CONDITION_NOTIFY(ULyraCombatSet, BaseDamage, COND_OwnerOnly, REPNOTIFY_Always);
```

| 宏 | 出现 |
|---|---|
| `DOREPLIFETIME` | S07 02 / S08 05 / S08 08 / S09 01 |
| `DOREPLIFETIME_CONDITION` | S08 08 / S09 01 |
| **`DOREPLIFETIME_CONDITION_NOTIFY`** | ★ 本轮首次 |

- `COND_OwnerOnly`：只复制给拥有者
- `REPNOTIFY_Always`：值没变也触发 RepNotify
- ★ **第 1 实参写具体类名 `ULyraCombatSet`，不是 `ThisClass`**

### ④ `GAMEPLAYATTRIBUTE_REPNOTIFY`（`.cpp` 29 / 34）★ 全工程首次

```cpp
GAMEPLAYATTRIBUTE_REPNOTIFY(ULyraCombatSet, BaseDamage, OldValue);
```

### ⑤ 构造函数初始值（`.cpp` 13~17）

```cpp
ULyraCombatSet::ULyraCombatSet()
	: BaseDamage(0.0f)
	, BaseHeal(0.0f)
{
}
```

### ⑥ 构造函数**无参数**（`.h` 27）

`ULyraCombatSet();` —— 对比前面那些 `= FObjectInitializer::Get()`。

### ⑦ `.cpp` 第 5 行**带前缀重复 include**

```cpp
#include "AbilitySystem/Attributes/LyraAttributeSet.h"
```

（`.h` 第 6 行已经 `#include "LyraAttributeSet.h"`）

### ⑧ `.h` 块注释 6 行已译中文

---

## 三、内部结构全景

```text
LyraCombatSet.h（49 行 / 含注释 70 行）
├─ #pragma once（3）
├─ #include "AbilitySystemComponent.h"（5）
├─ #include "LyraAttributeSet.h"（6）
├─ #include "LyraCombatSet.generated.h"（8）
├─ 2 个前置声明（10~11）★ 用不到
├─ /** 块注释 */（14~19）★ 已译中文
├─ UCLASS(BlueprintType)（20）
├─ class ULyraCombatSet : public ULyraAttributeSet（21~49）
│  ├─ GENERATED_BODY()（23）
│  ├─ public:（25）构造函数 + 两个 ATTRIBUTE_ACCESSORS（27~30）
│  ├─ protected:（32）两个 OnRep（34~38）
│  └─ private:（40）两个 FGameplayAttributeData（42~48）
└─ };

LyraCombatSet.cpp（36 行 / 含注释 51 行）
├─ #include "LyraCombatSet.h"（3）
├─ #include "AbilitySystem/Attributes/LyraAttributeSet.h"（5）
├─ #include "Net/UnrealNetwork.h"（6）
├─ UE_INLINE_GENERATED_CPP_BY_NAME（8）
├─ class FLifetimeProperty;（10）
├─ 构造函数（13~17）
├─ GetLifetimeReplicatedProps（19~25）
├─ OnRep_BaseDamage（27~30）
└─ OnRep_BaseHeal（32~35）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `AbilitySystemComponent.h` | `FGameplayAttributeData` / GAS 宏 | 引擎 GAS | ✅ |
| `LyraAttributeSet.h` | `ULyraAttributeSet` 基类 | **S10 第 01 轮** | ✅ |
| `Net/UnrealNetwork.h` | `DOREPLIFETIME_CONDITION_NOTIFY` | 引擎 | ✅ |

> ✅ **本轮零悬空依赖，可独立编译**。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 27 行 构造函数**无参数**。
3. ⚠️ `.h` 29~30 行 `ATTRIBUTE_ACCESSORS(...);` **末尾分号**。
4. ⚠️ `.h` 43 / 47 行 `ReplicatedUsing = `（有空格）、`Meta = (...)`（**大写 M**）、`Category = "Lyra|Combat"`（带竖线）。
5. ⚠️ `.cpp` 23 / 24 行 `DOREPLIFETIME_CONDITION_NOTIFY` 第 1 实参写**类名**。
6. ⚠️ `.cpp` 5 行 **带前缀重复 include**。
7. 敲完说「下一步」→ 剔注释逐字比对 → 发第 3 轮 `Attributes\LyraHealthSet.h` + `.cpp`（97 + 234 行）。

---

## 六、本文件在项目里的位置

```text
现在：战斗数值（BaseDamage / BaseHeal）
往后：
├─ 03 LyraHealthSet（Health / MaxHealth + Meta Attribute）
├─ 04 LyraDamageExecution（读 BaseDamage）
└─ 05 LyraHealExecution（读 BaseHeal）
```

---

**下一步**：第 3 轮 `Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h` + `.cpp`（97 + 234 行）。