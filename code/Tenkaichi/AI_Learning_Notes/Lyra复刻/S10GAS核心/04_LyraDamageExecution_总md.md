# 04 — `AbilitySystem\Executions\LyraDamageExecution.h` + `.cpp` —— 总 md

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution.h`（**28 行**）+ `.cpp`（**138 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution.h` + `.cpp`
> **⚠️ S10 第 4 轮 —— 新建目录 `Source\LyraGame\AbilitySystem\Executions\`**。
> ⚠️ 本轮 `.cpp` 第 6 行 `LyraGameplayEffectContext.h` **悬空**（S10 第 19 轮才建）→ 现在编不过。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、大白话：这个文件是干嘛的

🔑 **一句话**：**伤害的计算公式** —— GAS 有一张「配方」，告诉你「怎么把基础伤害算成最终伤害」。

```text
基础伤害 BaseDamage（来自 CombatSet）
   × 距离衰减   （离得远就打不准）
   × 材质衰减   （打到硬材质伤害低）
   × 队伍倍率   （同队 / 无效 → 0）
   ─────────────────────────────
   = 最终伤害 DamageDone
   → 输出一个 Damage 修饰器
   → HealthSet 的 PostExecute 收到：SetHealth(Health - Damage)
```

**就这一条线**：
```
CombatSet.BaseDamage ─▶ DamageExecution 算 ─▶ HealthSet.Damage ─▶ HealthSet.PostExecute 扣 Health
```

---

## 二、代码骨架（四段）

### ① 捕获定义（`.cpp` 13~27）

```cpp
struct FDamageStatics
{
	FGameplayEffectAttributeCaptureDefinition BaseDamageDef;
	FDamageStatics()
	{
		BaseDamageDef = FGameplayEffectAttributeCaptureDefinition(ULyraCombatSet::GetBaseDamageAttribute(), EGameplayEffectAttributeCaptureSource::Source, true);
	}
};
static FDamageStatics& DamageStatics()
{
	static FDamageStatics Statics;
	return Statics;
}
```

- 捕获定义：**属性 + 从谁身上取（Source）+ 是否快照（true）**
- 静态局部单例只构造一次

### ② 构造函数登记（`.cpp` 30~33）

```cpp
ULyraDamageExecution::ULyraDamageExecution()
{
	RelevantAttributesToCapture.Add(DamageStatics().BaseDamageDef);
}
```

### ③ 算基础值 + 取上下文（`.cpp` 38~50）

```cpp
const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
FLyraGameplayEffectContext* TypedContext = FLyraGameplayEffectContext::ExtractEffectContext(Spec.GetContext());
check(TypedContext);
...
float BaseDamage = 0.0f;
ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().BaseDamageDef, EvaluateParameters, BaseDamage);
```

### ④ 三个倍率 + 输出（`.cpp` 89~136）

```cpp
// 队伍倍率：能不能打
DamageInteractionAllowedMultiplier = TeamSubsystem->CanCauseDamage(EffectCauser, HitActor) ? 1.0 : 0.0;

// 距离衰减 / 材质衰减（来自 ILyraAbilitySourceInterface）
PhysicalMaterialAttenuation = AbilitySource->GetPhysicalMaterialAttenuation(PhysMat, SourceTags, TargetTags);
DistanceAttenuation = AbilitySource->GetDistanceAttenuation(Distance, SourceTags, TargetTags);

// 最终
const float DamageDone = FMath::Max(BaseDamage * DistanceAttenuation * PhysicalMaterialAttenuation * DamageInteractionAllowedMultiplier, 0.0f);

if (DamageDone > 0.0f)
{
	OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(ULyraHealthSet::GetDamageAttribute(), EGameplayModOp::Additive, DamageDone));
}
```

---

## 三、这个文件教的知识点

| 知识点 | 体现在哪 |
|---|---|
| `UGameplayEffectExecutionCalculation` 子类 | `.h` 第 18 行 |
| `Execute_Implementation` 覆写 | `.h` 第 28 行 / `.cpp` 第 35 行 |
| 捕获属性（Capture） | `.cpp` 第 32 行 `RelevantAttributesToCapture.Add(...)` + 第 50 行 `AttemptCalculateCapturedAttributeMagnitude` |
| 静态单例 `FDamageStatics` | `.cpp` 第 13~27 行 |
| `#if WITH_SERVER_CODE` | `.cpp` 第 37 / 137 行 |
| 无命中结果兜底 | `.cpp` 第 64~86 行（回退到 `GetAvatarActor_Direct()` 的位置） |
| 队伍规则倍率 | `.cpp` 第 89~97 行 |
| 距离衰减三种来源 | `.cpp` 第 100~127 行（`HasOrigin` / `EffectCauser` / 兜底） |
| 输出修饰器 | `.cpp` 第 135 行 |

---

## 四、内部结构全景

```text
LyraDamageExecution.h（29 行 / 含注释 40 行）
├─ #pragma once（3）
├─ #include "GameplayEffectExecutionCalculation.h"（5）
├─ #include "LyraDamageExecution.generated.h"（7）
├─ class UObject;（9）★ 用不到
├─ /** 块注释 */（12~16）★ 已译中文
├─ UCLASS()（17）
├─ class ULyraDamageExecution : public UGameplayEffectExecutionCalculation（18~29）
│  ├─ GENERATED_BODY()（20）
│  ├─ public:（22）构造函数（24）
│  └─ protected:（26）Execute_Implementation（28）
└─ };

LyraDamageExecution.cpp（138 行 / 含注释 202 行）
├─ 7 个 include（3~9）
├─ UE_INLINE_GENERATED_CPP_BY_NAME（11）
├─ struct FDamageStatics（13~21）
├─ static FDamageStatics& DamageStatics()（23~27）
├─ 构造函数（30~33）
└─ Execute_Implementation（35~138）
   └─ #if WITH_SERVER_CODE … #endif（37~137）
```

---

## 五、依赖分析

| 依赖 | 作用 | 来源 | 状态 |
|---|---|---|---|
| `GameplayEffectExecutionCalculation.h` | `UGameplayEffectExecutionCalculation` | 引擎 GAS | ✅ |
| `AbilitySystem/Attributes/LyraHealthSet.h` | S10 第 3 轮 | 已建 | ✅ |
| `AbilitySystem/Attributes/LyraCombatSet.h` | S10 第 2 轮 | 已建 | ✅ |
| `AbilitySystem/LyraGameplayEffectContext.h` | `FLyraGameplayEffectContext` | **S10 第 19 轮** | ⚠️ **悬空** |
| `AbilitySystem/LyraAbilitySourceInterface.h` | `ILyraAbilitySourceInterface` | **S06 已建** | ✅ |
| `Teams/LyraTeamSubsystem.h` | `ULyraTeamSubsystem` | **S09 第 6 轮** | ✅ |
| `Engine/World.h` | `UWorld` | 引擎 | ✅ |

> ⚠️ **`.cpp` 第 6 行无条件 include → 现在编不过**（等第 19 轮）。

---

## 六、怎么教（推进节奏）

1. **只出两件**（总 md + 复制文件 md），**无 json**。
2. ⚠️ 先**新建目录** `Source\LyraGame\AbilitySystem\Executions\`。
3. ⚠️ `.cpp` 第 13~21 行 `struct FDamageStatics` + 第 23~27 行静态单例函数 `DamageStatics()`。
4. ⚠️ `.cpp` 第 37 / 137 行 `#if WITH_SERVER_CODE` / `#endif // #if WITH_SERVER_CODE`（带注释）。
5. ⚠️ `.cpp` 第 100 行 `double Distance = WORLD_MAX;` —— **double** 不是 float。
6. ⚠️ `.cpp` 第 135 行 `AddOutputModifier(FGameplayModifierEvaluatedData(...))`。
7. 敲完说「下一步」→ 剔注释逐字比对 → 发第 5 轮 `Executions\LyraHealExecution.h` + `.cpp`（29 + 56 行）。

---

## 七、本文件在项目里的位置

```text
现在：伤害的计算公式（GE 的 Execution）
往后：
├─ 05 LyraHealExecution（治疗版：+Health）
├─ 06 LyraGameplayAbility（能力基类：谁触发这个 Execution）
└─ 19 LyraGameplayEffectContext（本轮 `.cpp` 悬空的那个类）
```

---

**下一步**：第 5 轮 `Source\LyraGame\AbilitySystem\Executions\LyraHealExecution.h` + `.cpp`（29 + 56 行）。