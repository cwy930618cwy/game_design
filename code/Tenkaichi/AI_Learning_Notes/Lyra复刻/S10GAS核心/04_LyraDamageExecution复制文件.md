# 04 — `AbilitySystem\Executions\LyraDamageExecution.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution.h`（**28 行**）+ `.cpp`（**138 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文）。
> ⚠️ **S10 第 4 轮 —— 新建目录 `Source\LyraGame\AbilitySystem\Executions\`**。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraDamageExecution.h`（28 行代码 / 40 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入 GAS 执行计算基类头；UGameplayEffectExecutionCalculation（本类的父类）在这里
#include "GameplayEffectExecutionCalculation.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraDamageExecution.generated.h"

// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;


/**
 * ULyraDamageExecution
 *
 *	GameplayEffect 用来对生命属性施加伤害的 Execution（执行计算）。
 */
// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承 GE 执行计算基类；★ 没有 LYRAGAME_API
class ULyraDamageExecution : public UGameplayEffectExecutionCalculation
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明（实现在 .cpp 第 30~33 行）
	ULyraDamageExecution();

// 访问修饰符 protected
protected:

	// 覆写：执行计算（算伤害 → 输出 Damage 修饰器）
	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;
};
```

---

## 二、`LyraDamageExecution.cpp`（138 行代码 / 202 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraDamageExecution.h"
// 引入生命属性集头（S10 第 3 轮已建）
#include "AbilitySystem/Attributes/LyraHealthSet.h"
// 引入战斗属性集头（S10 第 2 轮已建）
#include "AbilitySystem/Attributes/LyraCombatSet.h"
// 引入 GE 上下文头（S10 第 19 轮才建）
#include "AbilitySystem/LyraGameplayEffectContext.h"
// 引入能力来源接口头（S06 已建）
#include "AbilitySystem/LyraAbilitySourceInterface.h"
// 引入世界头；UWorld 需要
#include "Engine/World.h"
// 引入队伍子系统头（S09 第 6 轮已建）
#include "Teams/LyraTeamSubsystem.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraDamageExecution)

// 捕获定义容器：把要读的属性（BaseDamage）包装成 CaptureDefinition
struct FDamageStatics
{
	// 捕获定义：BaseDamage 从 Source（发起方）取
	FGameplayEffectAttributeCaptureDefinition BaseDamageDef;

	// 构造函数：给捕获定义赋值
	FDamageStatics()
	{
		// 三实参：属性 / 捕获来源（Source 发起方）/ 快照（true）
		BaseDamageDef = FGameplayEffectAttributeCaptureDefinition(ULyraCombatSet::GetBaseDamageAttribute(), EGameplayEffectAttributeCaptureSource::Source, true);
	}
};

// 单例函数：返回文件作用域的 FDamageStatics（只构造一次）
static FDamageStatics& DamageStatics()
{
	// 静态局部变量：第一次调用时构造
	static FDamageStatics Statics;
	// 返回它的引用
	return Statics;
}


// 构造函数：把 BaseDamage 的捕获定义注册进 RelevantAttributesToCapture
ULyraDamageExecution::ULyraDamageExecution()
{
	// 告诉 GAS：我要读 BaseDamage
	RelevantAttributesToCapture.Add(DamageStatics().BaseDamageDef);
}

// 覆写 Execute_Implementation：算出最终伤害后输出一个 Damage 修饰器
void ULyraDamageExecution::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
// 只在服务器代码里编译（客户端算伤害没意义）
#if WITH_SERVER_CODE
	// 取本次 GE 的 Spec
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	// 从 Spec 的上下文里取出 Lyra 版上下文（ExtractEffectContext 是静态方法）
	FLyraGameplayEffectContext* TypedContext = FLyraGameplayEffectContext::ExtractEffectContext(Spec.GetContext());
	// 必须非空
	check(TypedContext);

	// 源标签（发起方）
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	// 目标标签（受击方）
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	// 聚合求值参数
	FAggregatorEvaluateParameters EvaluateParameters;
	// 把源标签填进去
	EvaluateParameters.SourceTags = SourceTags;
	// 把目标标签填进去
	EvaluateParameters.TargetTags = TargetTags;

	// 结果：基础伤害，默认 0
	float BaseDamage = 0.0f;
	// 计算捕获到的 BaseDamage 数值
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().BaseDamageDef, EvaluateParameters, BaseDamage);

	// 取上下文里的物理造成者
	const AActor* EffectCauser = TypedContext->GetEffectCauser();
	// 取上下文里的命中结果（可能为空）
	const FHitResult* HitActorResult = TypedContext->GetHitResult();

	// 命中的 Actor，默认空
	AActor* HitActor = nullptr;
	// 命中位置，默认零向量
	FVector ImpactLocation = FVector::ZeroVector;
	// 命中法线，默认零向量
	FVector ImpactNormal = FVector::ZeroVector;
	// 射线起点，默认零向量
	FVector StartTrace = FVector::ZeroVector;
	// 射线终点，默认零向量
	FVector EndTrace = FVector::ZeroVector;

	// 命中 Actor、表面、部位、距离都要看有没有命中结果
	// 直接施加（没打中目标）的 Effect 永远不带命中结果，必须回退到默认信息
	if (HitActorResult)
	{
		// 取命中结果引用
		const FHitResult& CurHitResult = *HitActorResult;
		// 从 HitObjectHandle 取 Actor
		HitActor = CurHitResult.HitObjectHandle.FetchActor();
		// 取到 Actor 了
		if (HitActor)
		{
			// 命中位置
			ImpactLocation = CurHitResult.ImpactPoint;
			// 命中法线
			ImpactNormal = CurHitResult.ImpactNormal;
			// 射线起点
			StartTrace = CurHitResult.TraceStart;
			// 射线终点
			EndTrace = CurHitResult.TraceEnd;
		}
	}

	// 处理「没有命中结果」或「命中结果没给出 Actor」的情况
	UAbilitySystemComponent* TargetAbilitySystemComponent = ExecutionParams.GetTargetAbilitySystemComponent();
	// 还没拿到 HitActor
	if (!HitActor)
	{
		// 退回到目标的 Avatar Actor（属性集所在的那个 Actor）
		HitActor = TargetAbilitySystemComponent ? TargetAbilitySystemComponent->GetAvatarActor_Direct() : nullptr;
		// 取到了
		if (HitActor)
		{
			// 用 Actor 的位置当命中位置
			ImpactLocation = HitActor->GetActorLocation();
		}
	}

	// 应用队伍伤害 / 自伤等规则
	float DamageInteractionAllowedMultiplier = 0.0f;
	// 有命中目标才判断
	if (HitActor)
	{
		// 取队伍子系统
		ULyraTeamSubsystem* TeamSubsystem = HitActor->GetWorld()->GetSubsystem<ULyraTeamSubsystem>();
		// 子系统必须存在
		if (ensure(TeamSubsystem))
		{
			// 能造成伤害 → 乘 1.0；不能（同队 / 无效）→ 乘 0.0
			DamageInteractionAllowedMultiplier = TeamSubsystem->CanCauseDamage(EffectCauser, HitActor) ? 1.0 : 0.0;
		}
	}

	// 计算距离
	double Distance = WORLD_MAX;

	// 上下文里存了原点
	if (TypedContext->HasOrigin())
	{
		// 用原点与命中位置算距离
		Distance = FVector::Dist(TypedContext->GetOrigin(), ImpactLocation);
	}
	// 否则用造成者的位置
	else if (EffectCauser)
	{
		// 用造成者位置与命中位置算距离
		Distance = FVector::Dist(EffectCauser->GetActorLocation(), ImpactLocation);
	}
	// 两样都没有
	else
	{
		// 报警告：算不出伤害来源位置，回退到 WORLD_MAX
		ensureMsgf(false, TEXT("Damage Calculation cannot deduce a source location for damage coming from %s; Falling back to WORLD_MAX dist!"), *GetPathNameSafe(Spec.Def));
	}

	// 应用能力来源的倍率修饰器
	float PhysicalMaterialAttenuation = 1.0f;
	// 距离衰减，默认 1
	float DistanceAttenuation = 1.0f;
	// 上下文带能力来源接口
	if (const ILyraAbilitySourceInterface* AbilitySource = TypedContext->GetAbilitySource())
	{
		// 上下文带物理材质
		if (const UPhysicalMaterial* PhysMat = TypedContext->GetPhysicalMaterial())
		{
			// 问能力来源：这个物理材质的衰减倍率
			PhysicalMaterialAttenuation = AbilitySource->GetPhysicalMaterialAttenuation(PhysMat, SourceTags, TargetTags);
		}

		// 问能力来源：这个距离的衰减倍率
		DistanceAttenuation = AbilitySource->GetDistanceAttenuation(Distance, SourceTags, TargetTags);
	}
	// 距离衰减不小于 0
	DistanceAttenuation = FMath::Max(DistanceAttenuation, 0.0f);

	// 钳制是在「伤害折算成 -Health」时才做的
	const float DamageDone = FMath::Max(BaseDamage * DistanceAttenuation * PhysicalMaterialAttenuation * DamageInteractionAllowedMultiplier, 0.0f);

	// 最终伤害大于 0 才输出
	if (DamageDone > 0.0f)
	{
		// 输出一个 Damage 修饰器（会被 HealthSet 的 PostExecute 折算成 -Health）
		OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(ULyraHealthSet::GetDamageAttribute(), EGameplayModOp::Additive, DamageDone));
	}
// 服务器代码条件编译结束
#endif // #if WITH_SERVER_CODE
}
```

---

## 用大白话讲一遍（参考「文章总结」的写法）

**一句话**：这是**伤害的计算公式** —— 一张「怎么算伤害」的配方，GAS 按它算出一次伤害。

```text
打出 100 基础伤害 ──▶ 距离衰减 ──▶ 物理材质衰减 ──▶ 能不能打（队伍规则）
                                                        │
                       最终 = BaseDamage × 距离 × 材质 × 队伍倍率
                                                        │
                                          输出一个 Damage 修饰器
                                                        │
                        HealthSet 的 PostGameplayEffectExecute 收到：
                                    SetHealth(Health - Damage)
```

**四行代码看懂它**：

```cpp
// ① 我要读谁的 BaseDamage（构造函数里登记）
RelevantAttributesToCapture.Add(DamageStatics().BaseDamageDef);

// ② 把 BaseDamage 算出来
ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(..., BaseDamage);

// ③ 乘三个倍率：距离 × 材质 × 队伍
DamageInteractionAllowedMultiplier = TeamSubsystem->CanCauseDamage(EffectCauser, HitActor) ? 1.0 : 0.0;

// ④ 最终伤害 > 0 → 输出一个 Damage 修饰器
OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(ULyraHealthSet::GetDamageAttribute(), EGameplayModOp::Additive, DamageDone));
```

---

## 它和前面文件怎么接上

| 你在哪看到的 | 属于哪一轮 | 干嘛 |
|---|---|---|
| `ULyraCombatSet::GetBaseDamageAttribute()` | S10 第 2 轮 | **提供基础伤害数值**（BaseDamage） |
| `ULyraHealthSet::GetDamageAttribute()` | S10 第 3 轮 | **伤害落到的属性**（HealthSet 的 PostExecute 把它折算成 `-Health`） |
| `ULyraTeamSubsystem::CanCauseDamage` | S09 第 6 轮 | **队伍规则**：同队 / 无效目标 → 倍率 0 |
| `ILyraAbilitySourceInterface` | S06 | **能力来源接口**：距离衰减 / 材质衰减（S16 才能实现） |
| `FLyraGameplayEffectContext` | S10 第 19 轮 | **上下文**：存命中结果 / 物理材质 / 能力来源（现在还没建） |

**就一条线**：
```
CombatSet.BaseDamage  ──▶  DamageExecution 算 ──▶  HealthSet.Damage  ──▶  HealthSet.PostExecute 扣 Health
```

---

## 这个文件教的知识点

| 知识点 | 在这文件里体现在哪 |
|---|---|
| `UGameplayEffectExecutionCalculation` 子类 | `.h` 第 18 行 —— 继承它才能当 GE 的执行计算 |
| `Execute_Implementation` 覆写 | `.h` 第 28 行 / `.cpp` 第 35 行 |
| 捕获属性（Capture） | `.cpp` 第 32 行 `RelevantAttributesToCapture.Add(...)` + 第 50 行 `AttemptCalculateCapturedAttributeMagnitude` |
| 静态单例 `FDamageStatics` | `.cpp` 第 13~27 行 —— 捕获定义只用构造一次 |
| `#if WITH_SERVER_CODE` | `.cpp` 第 37 / 137 行 —— 只有服务器算伤害 |
| 无命中结果时的兜底 | `.cpp` 第 64~86 行 —— 退回到目标的 Avatar Actor |
| 队伍规则倍率 | `.cpp` 第 89~97 行 —— `CanCauseDamage` 返回 bool → 1.0 / 0.0 |
| 距离衰减 | `.cpp` 第 100~127 行 —— `TypedContext->HasOrigin()` / `EffectCauser` 三种分支 |
| 输出修饰器 | `.cpp` 第 135 行 `AddOutputModifier(FGameplayModifierEvaluatedData(...))` |

**你之前晕的「Execution 是什么」就在这**：它就是一段 C++，**GAS 调它来算数**，算完把结果（修饰器）交回去，别的代码不用管怎么算的。

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| 新建目录 | `Source\LyraGame\AbilitySystem\Executions\` |
| `.h` 行数 | 代码 28 行 / 含注释 40 行 |
| `.cpp` 行数 | 代码 138 行 / 含注释 202 行 |
| `.h` 第 18 行 | `class ULyraDamageExecution : public UGameplayEffectExecutionCalculation` |
| `.h` 第 28 行 | `virtual void Execute_Implementation(...) const override;` —— 末尾 **const** |
| `.cpp` 第 13~21 行 | `struct FDamageStatics` + `BaseDamageDef` 捕获定义（3 实参） |
| `.cpp` 第 23~27 行 | `static FDamageStatics& DamageStatics()` 静态局部单例 |
| `.cpp` 第 32 行 | `RelevantAttributesToCapture.Add(DamageStatics().BaseDamageDef);` |
| `.cpp` 第 37 / 137 行 | `#if WITH_SERVER_CODE` / `#endif // #if WITH_SERVER_CODE` |
| `.cpp` 第 39 行 | `FLyraGameplayEffectContext::ExtractEffectContext(Spec.GetContext())` ★ **悬空（第 19 轮才建）** |
| `.cpp` 第 61~63 行 | 3 行英文注释已译中文 |
| `.cpp` 第 95 行 | `TeamSubsystem->CanCauseDamage(EffectCauser, HitActor) ? 1.0 : 0.0` |
| `.cpp` 第 100 行 | `double Distance = WORLD_MAX;` —— **double** 不是 float |
| `.cpp` 第 112 行 | `ensureMsgf(false, TEXT("..."), *GetPathNameSafe(Spec.Def));` |
| `.cpp` 第 130 行 | `FMath::Max(BaseDamage * ... * DamageInteractionAllowedMultiplier, 0.0f)` |
| `.cpp` 第 135 行 | `OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(ULyraHealthSet::GetDamageAttribute(), EGameplayModOp::Additive, DamageDone));` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution.h:1-29`
- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Executions\LyraDamageExecution.cpp:1-138`
- `UGameplayEffectExecutionCalculation`：`GameplayEffectExecutionCalculation.h`
- `ULyraCombatSet`：S10 第 2 轮；`ULyraHealthSet`：S10 第 3 轮；`ULyraTeamSubsystem`：S09 第 6 轮
- `FLyraGameplayEffectContext`：**S10 第 19 轮才建**（`.cpp` 第 6 行无条件 include → 现在编不过）
- `ILyraAbilitySourceInterface`：S06 已建