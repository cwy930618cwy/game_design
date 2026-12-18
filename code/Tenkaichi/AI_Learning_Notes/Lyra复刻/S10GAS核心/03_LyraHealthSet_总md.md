# 03 — `AbilitySystem\Attributes\LyraHealthSet.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h`（**97 行**）+ `.cpp`（**234 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h` + `.cpp`
> **⚠️ S10 第 3 轮**（`AbilitySystem\Attributes\` 已建）。
> **⚠️ 全工程首次**：`UE_DECLARE_GAMEPLAY_TAG_EXTERN` / `UE_DEFINE_GAMEPLAY_TAG`（原生标签）、`PreGameplayEffectExecute` / `PostGameplayEffectExecute`、`PreAttributeBaseChange` / `PreAttributeChange` / `PostAttributeChange`、Meta Attribute（Healing / Damage）、`mutable` 委托成员、`HideFromModifiers`、`COND_None`。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、这个文件解决什么问题（为什么）

🔑 **一句话比喻**：**血条的规则书** —— `Health` / `MaxHealth` 两个状态属性 + `Healing` / `Damage` 两个一次性「Meta 属性」，再加上「什么时候钳制、什么时候判死」。

```text
ULyraHealthSet（ULyraAttributeSet 派生）

属性：
├─ Health    （当前生命，默认 100，对修饰器隐藏 → 只有 Execution 能改）
├─ MaxHealth （最大生命，默认 100）
├─ Healing   （Meta：一次性治疗输入 → 折算成 +Health 后清零）
└─ Damage    （Meta：一次性伤害输入 → 折算成 -Health 后清零）

三个委托（mutable FLyraAttributeEvent）：
├─ OnHealthChanged / OnMaxHealthChanged / OnOutOfHealth

五个钩子：
├─ PreGameplayEffectExecute   → 免疫 / GodMode 把伤害改 0（return false 拦截）
├─ PostGameplayEffectExecute  → Damage/Healing 折算进 Health + 发伤害消息 + 广播委托
├─ PreAttributeBaseChange     → ClampAttribute
├─ PreAttributeChange         → ClampAttribute
└─ PostAttributeChange        → MaxHealth 变小时把 Health 压到新上限

五个原生标签（.cpp 用 UE_DEFINE_GAMEPLAY_TAG 定义）：
├─ TAG_Gameplay_Damage / TAG_Gameplay_DamageImmunity
├─ TAG_Gameplay_DamageSelfDestruct / TAG_Gameplay_FellOutOfWorld
└─ TAG_Lyra_Damage_Message
```

---

## 二、十三个要点

### ① 原生标签（`.h` 14~18 / `.cpp` 15~19）★

```cpp
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_Damage);         // .h
UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_Damage, "Gameplay.Damage"); // .cpp
```

| 宏 | 位置 | 作用 |
|---|---|---|
| `UE_DECLARE_GAMEPLAY_TAG_EXTERN(名字)` | `.h` | 声明 FNativeGameplayTag 全局对象 |
| `UE_DEFINE_GAMEPLAY_TAG(名字, "字符串")` | `.cpp` | 定义（点分路径） |

5 个标签字符串：`"Gameplay.Damage"` / `"Gameplay.DamageImmunity"` / `"Gameplay.Damage.SelfDestruct"` / `"Gameplay.Damage.FellOutOfWorld"` / `"Lyra.Damage.Message"`

### ② `mutable FLyraAttributeEvent` ×3（`.h` 44 / 47 / 50）★

```cpp
mutable FLyraAttributeEvent OnHealthChanged;
mutable FLyraAttributeEvent OnMaxHealthChanged;
mutable FLyraAttributeEvent OnOutOfHealth;
```

★ `mutable`：要在 const 成员函数里也能广播。

### ③ 两个 GE 钩子（`.h` 60~61 / `.cpp` 68 / 108）★

- `PreGameplayEffectExecute`：有 `TAG_Gameplay_DamageImmunity` 或 `Cheat_GodMode` → 伤害改 0 并 `return false`
- `PostGameplayEffectExecute`：`Damage` → `SetHealth(Clamp(Health - Damage, MinimumHealth, MaxHealth))` + `SetDamage(0)`；`Healing` 同理；发 `FLyraVerbMessage`（`UGameplayMessageSubsystem`）；广播三个委托

### ④ 三个属性钩子（`.h` 63~65 / `.cpp` 185~219）★

| 钩子 | 本文件做什么 |
|---|---|
| `PreAttributeBaseChange`（**带 const**） | `ClampAttribute` |
| `PreAttributeChange` | `ClampAttribute` |
| `PostAttributeChange` | MaxHealth 变小时 `ApplyModToAttribute(..., Override, NewValue)`；生命回升清 `bOutOfHealth` |

### ⑤ `ClampAttribute`（`.cpp` 221~233）

```cpp
if (Attribute == GetHealthAttribute()) NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
else if (Attribute == GetMaxHealthAttribute()) NewValue = FMath::Max(NewValue, 1.0f);
```

### ⑥ Meta Attribute 的 `UPROPERTY`（`.h` 91 / 95）★

```cpp
UPROPERTY(BlueprintReadOnly, Category="Lyra|Health", Meta=(HideFromModifiers, AllowPrivateAccess=true))
FGameplayAttributeData Damage;
```

★ 这里 `Meta=(...)` **等号两边无空格**；而第 72 / 76 行 `ReplicatedUsing = OnRep_Health` **有空格**（源项目混合风格，照抄）。

### ⑦ 构造函数初值（`.cpp` 21~28）

`: Health(100.0f)` / `, MaxHealth(100.0f)`；`bOutOfHealth = false` 等三个清零。

### ⑧ `COND_None`（`.cpp` 34~35）

`DOREPLIFETIME_CONDITION_NOTIFY(ULyraHealthSet, Health, COND_None, REPNOTIFY_Always);`
（02 号是 `COND_OwnerOnly`）

### ⑨ `.cpp` **第 48 行是一个 Tab 的空白行**

### ⑩ `.h` 第 82 / 87 行**行尾有空格**

### ⑪ `#if !UE_BUILD_SHIPPING` 两处（`.cpp` 89 / 115）

末尾都是 `#endif // #if !UE_BUILD_SHIPPING`。

### ⑫ `FLyraVerbMessage` 广播（`.cpp` 133~144）

`UGameplayMessageSubsystem::Get(GetWorld()).BroadcastMessage(Message.Verb, Message);`

### ⑬ `OnRep_Health` 里广播委托（`.cpp` 38~57）

前三个实参传 `nullptr`（无 Instigator / Causer / EffectSpec）。

---

## 三、内部结构全景

```text
LyraHealthSet.h（97 行 / 含注释 136 行）
├─ #pragma once（3）
├─ 3 个 include（5~7）
├─ #include "LyraHealthSet.generated.h"（9）
├─ 2 个前置声明（11~12）★ 用不到
├─ 5 个原生标签声明（14~18）★ 首次
├─ struct FGameplayEffectModCallbackData;（20）
├─ /** 块注释 */（23~28）★ 已译中文
├─ UCLASS(BlueprintType)（29）
├─ class ULyraHealthSet : public ULyraAttributeSet（30~97）
│  ├─ GENERATED_BODY()（32）
│  ├─ public:（34）构造函数 + 4 个 ATTRIBUTE_ACCESSORS（36~41）
│  │  └─ 3 个 mutable 委托（44~50）
│  ├─ protected:（52）2 个 OnRep + 5 个钩子 + ClampAttribute（54~67）
│  └─ private:（69）4 个属性 + 3 个 bool/float（72~96）
└─ };

LyraHealthSet.cpp（234 行 / 含注释 327 行）
├─ 9 个 include（3~11）
├─ UE_INLINE_GENERATED_CPP_BY_NAME（13）
├─ 5 个 UE_DEFINE_GAMEPLAY_TAG（15~19）★ 首次
├─ 构造函数（21~28）
├─ GetLifetimeReplicatedProps（30~36）
├─ OnRep_Health（38~57）★ 【第 48 行 Tab 空行】
├─ OnRep_MaxHealth（59~66）
├─ PreGameplayEffectExecute（68~106）
├─ PostGameplayEffectExecute（108~183）
├─ PreAttributeBaseChange（185~190）
├─ PreAttributeChange（192~197）
├─ PostAttributeChange（199~219）
└─ ClampAttribute（221~233）
```

---

## 四、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `AbilitySystemComponent.h` | GAS 基础 | 引擎 GAS | ✅ |
| `LyraAttributeSet.h` | `ULyraAttributeSet` | **S10 第 01 轮** | ✅ |
| `NativeGameplayTags.h` | 原生标签宏 | 引擎 | ✅ |
| `LyraGameplayTags.h` | `Cheat_GodMode` 等 | **S00 已建** | ✅ |
| `GameplayEffectExtension.h` | `FGameplayEffectModCallbackData` | 引擎 GAS | ✅ |
| `Messages/LyraVerbMessage.h` | `FLyraVerbMessage` | **S06 第 09 轮** | ✅ |
| `GameFramework/GameplayMessageSubsystem.h` | `UGameplayMessageSubsystem` | **S01 插件** | ✅ |
| `AbilitySystem/LyraAbilitySystemComponent.h` | `ULyraAbilitySystemComponent` | **S10 第 14 轮** | ⚠️ **悬空** |

> ⚠️ **`.cpp` 第 7 行无条件 include → 本轮 `.cpp` 现在编不过**（等第 14 轮）。

---

## 五、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ `.h` 14~18 行 5 个原生标签；`.cpp` 15~19 行 5 个 `UE_DEFINE_GAMEPLAY_TAG`。
3. ⚠️ `.h` 44 / 47 / 50 行 **`mutable`** 修饰的多播委托。
4. ⚠️ `.h` 63 行 `PreAttributeBaseChange(...) const override` —— **带 const**。
5. ⚠️ `.h` 91 / 95 行 `Meta=(...)` **无空格**（对比 72 / 76 行 `ReplicatedUsing = ` 有空格）。
6. ⚠️ `.cpp` **第 48 行是一个 Tab 空行**。
7. ⚠️ `.h` 82 / 87 行**行尾有空格**。
8. ⚠️ `.cpp` 89 / 115 行 `#if !UE_BUILD_SHIPPING`，`#endif` 后带注释。
9. 敲完说「下一步」→ 剔注释逐字比对 → 发第 4 轮 `Executions\LyraDamageExecution.h` + `.cpp`（29 + 139 行）。

---

## 六、本文件在项目里的位置

```text
现在：血条规则书（属性 + 钩子 + 标签）
往后：
├─ 04 LyraDamageExecution（把 BaseDamage 算成 Damage → 落到这里）
├─ 05 LyraHealExecution（把 BaseHeal 算成 Healing）
└─ 14 LyraAbilitySystemComponent（本轮 `.cpp` 悬空的那个类）
```

---

**下一步**：第 4 轮 `Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution.h` + `.cpp`（29 + 139 行）。