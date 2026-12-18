# 03 — `AbilitySystem\Attributes\LyraHealthSet.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h`（**97 行**）+ `.cpp`（**234 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S10 第 3 轮**（`AbilitySystem\Attributes\` 目录已建）。
> ⚠️ **全工程首次**：`UE_DECLARE_GAMEPLAY_TAG_EXTERN` / `UE_DEFINE_GAMEPLAY_TAG`（原生标签）、`PreGameplayEffectExecute` / `PostGameplayEffectExecute`、`PreAttributeChange` / `PostAttributeChange`、`FGameplayAttributeData` 的 Meta Attribute（Healing / Damage）。
> ⚠️ **`.cpp` 第 48 行是一个 Tab 的空白行**（`'\t'`）；**`.h` 第 82 / 87 行行尾有空格**。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraHealthSet.h`（97 行代码 / 136 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入 GAS 能力系统组件头；FGameplayAttributeData / GAMEPLAYATTRIBUTE_* 宏在这里
#include "AbilitySystemComponent.h"
// 引入属性集基类头；ULyraAttributeSet（本类的父类）在这里（S10 第 1 轮已建）
#include "LyraAttributeSet.h"
// 引入原生标签头；UE_DECLARE_GAMEPLAY_TAG_EXTERN 宏在这里
#include "NativeGameplayTags.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraHealthSet.generated.h"

// 前置声明 UObject；★ 本文件其实用不到（源项目原文，照抄）
class UObject;
// 前置结构 FFrame；★ 本文件其实用不到（源项目原文，照抄）
struct FFrame;

// 声明原生标签：伤害（.cpp 里 UE_DEFINE_GAMEPLAY_TAG 定义）
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_Damage);
// 声明原生标签：伤害免疫
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_DamageImmunity);
// 声明原生标签：自爆伤害（不受免疫保护）
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_DamageSelfDestruct);
// 声明原生标签：掉出世界
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_FellOutOfWorld);
// 声明原生标签：伤害消息
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_Damage_Message);

// 前置结构 GameplayEffectModCallbackData；GAS 给 Effect 执行时的回调数据
struct FGameplayEffectModCallbackData;


/**
 * ULyraHealthSet
 *
 *	定义「承受伤害」所需属性的类。
 *	属性示例：生命、护盾、抗性等。
 */
// 声明为 UCLASS；★ BlueprintType（蓝图可当变量类型）
UCLASS(BlueprintType)
// 继承 Lyra 属性集基类；★ 没有 LYRAGAME_API
class ULyraHealthSet : public ULyraAttributeSet
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

	// 构造函数声明（实现在 .cpp 第 21~28 行）
	ULyraHealthSet();

	// 生成 Health 的四个存取函数
	ATTRIBUTE_ACCESSORS(ULyraHealthSet, Health);
	// 生成 MaxHealth 的四个存取函数
	ATTRIBUTE_ACCESSORS(ULyraHealthSet, MaxHealth);
	// 生成 Healing（治疗量 Meta 属性）的四个存取函数
	ATTRIBUTE_ACCESSORS(ULyraHealthSet, Healing);
	// 生成 Damage（伤害量 Meta 属性）的四个存取函数
	ATTRIBUTE_ACCESSORS(ULyraHealthSet, Damage);

	// 生命因伤害 / 治疗变化时广播的委托（客户端上部分信息可能缺失）
	mutable FLyraAttributeEvent OnHealthChanged;

	// 最大生命变化时广播的委托
	mutable FLyraAttributeEvent OnMaxHealthChanged;

	// 生命归零时广播的委托
	mutable FLyraAttributeEvent OnOutOfHealth;

// 访问修饰符 protected
protected:

	// 反射标记：这是复制回调
	UFUNCTION()
	// 复制回调：Health 变化时触发
	void OnRep_Health(const FGameplayAttributeData& OldValue);

	// 反射标记：这是复制回调
	UFUNCTION()
	// 复制回调：MaxHealth 变化时触发
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

	// 覆写：GE 执行前的拦截（可在这里把数值改成 0 拦截）
	virtual bool PreGameplayEffectExecute(FGameplayEffectModCallbackData& Data) override;
	// 覆写：GE 执行后的处理（把 Damage / Healing 折算进 Health）
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	// 覆写：属性基础值变化前的钳制
	virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
	// 覆写：属性当前值变化前的钳制
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	// 覆写：属性变化后的处理（最大生命变小时同步压缩当前生命）
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

	// 钳制属性值（Health 限 0~MaxHealth，MaxHealth 至少 1）
	void ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const;

// 访问修饰符 private
private:

	// 当前生命属性。受最大生命上限约束。对修饰器隐藏，只有执行才能改它。 
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "Lyra|Health", Meta = (HideFromModifiers, AllowPrivateAccess = true))
	// 字段本体：属性数据
	FGameplayAttributeData Health;

	// 当前最大生命属性。因为 GE 可以改它，所以它也是属性。
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "Lyra|Health", Meta = (AllowPrivateAccess = true))
	// 字段本体：属性数据
	FGameplayAttributeData MaxHealth;

	// 用来记录「生命是否已经归零」
	bool bOutOfHealth;

	// 记录任何变化之前的最大生命 
	float MaxHealthBeforeAttributeChange;
	// 记录任何变化之前的当前生命
	float HealthBeforeAttributeChange;

	// -------------------------------------------------------------------
	//	Meta 属性（非「状态型」的属性请统一放在下面） 
	// -------------------------------------------------------------------

	// 收入治疗量。它会直接映射成 +Health
	UPROPERTY(BlueprintReadOnly, Category="Lyra|Health", Meta=(AllowPrivateAccess=true))
	// 字段本体：Meta 属性数据
	FGameplayAttributeData Healing;

	// 收入伤害量。它会直接映射成 -Health
	UPROPERTY(BlueprintReadOnly, Category="Lyra|Health", Meta=(HideFromModifiers, AllowPrivateAccess=true))
	// 字段本体：Meta 属性数据
	FGameplayAttributeData Damage;
};
```

---

## 二、`LyraHealthSet.cpp`（234 行代码 / 327 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraHealthSet.h"
// 引入属性集基类头（带完整前缀 —— 源项目原文）
#include "AbilitySystem/Attributes/LyraAttributeSet.h"
// 引入全局标签头；LyraGameplayTags::Cheat_GodMode 等在这里
#include "LyraGameplayTags.h"
// 引入网络头；DOREPLIFETIME_CONDITION_NOTIFY 需要
#include "Net/UnrealNetwork.h"
// 引入 Lyra 能力系统组件头（S10 第 14 轮才建）
#include "AbilitySystem/LyraAbilitySystemComponent.h"
// 引入世界头；UWorld 需要
#include "Engine/World.h"
// 引入 GE 扩展头；FGameplayEffectModCallbackData 在这里
#include "GameplayEffectExtension.h"
// 引入消息结构头；FLyraVerbMessage 在这里（S06 第 9 轮已建）
#include "Messages/LyraVerbMessage.h"
// 引入玩法消息子系统头；UGameplayMessageSubsystem 在这里（S01 插件）
#include "GameFramework/GameplayMessageSubsystem.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraHealthSet)

// 定义原生标签：伤害
UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_Damage, "Gameplay.Damage");
// 定义原生标签：伤害免疫
UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_DamageImmunity, "Gameplay.DamageImmunity");
// 定义原生标签：自爆伤害
UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_DamageSelfDestruct, "Gameplay.Damage.SelfDestruct");
// 定义原生标签：掉出世界
UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_FellOutOfWorld, "Gameplay.Damage.FellOutOfWorld");
// 定义原生标签：伤害消息
UE_DEFINE_GAMEPLAY_TAG(TAG_Lyra_Damage_Message, "Lyra.Damage.Message");

// 构造函数：生命 / 最大生命默认 100，其他标记清零
ULyraHealthSet::ULyraHealthSet()
	// 初始化列表 1：Health 初值 100
	: Health(100.0f)
	// 初始化列表 2：MaxHealth 初值 100
	, MaxHealth(100.0f)
{
	// 还没「生命归零」
	bOutOfHealth = false;
	// 变化前的最大生命清 0
	MaxHealthBeforeAttributeChange = 0.0f;
	// 变化前的当前生命清 0
	HealthBeforeAttributeChange = 0.0f;
}

// 网络复制属性登记：Health 与 MaxHealth
void ULyraHealthSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	// 先调父类
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Health：复制给所有人（COND_None），且每次都触发 RepNotify
	DOREPLIFETIME_CONDITION_NOTIFY(ULyraHealthSet, Health, COND_None, REPNOTIFY_Always);
	// MaxHealth 同上
	DOREPLIFETIME_CONDITION_NOTIFY(ULyraHealthSet, MaxHealth, COND_None, REPNOTIFY_Always);
}

// 复制回调：Health 变化时通知 GAS 并广播委托
void ULyraHealthSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
	// GAS 的标准 RepNotify 处理宏
	GAMEPLAYATTRIBUTE_REPNOTIFY(ULyraHealthSet, Health, OldValue);

	// 调用变化回调，但没有发起者
	// 以后可能改成显式 RPC
	// 客户端上的这些事件不应该去改属性

	// 取当前生命
	const float CurrentHealth = GetHealth();
	// 变化的幅度（当前 - 旧值）
	const float EstimatedMagnitude = CurrentHealth - OldValue.GetCurrentValue();
	
	// 广播生命变化（发起者 / 造成者 / Spec 都是 nullptr）
	OnHealthChanged.Broadcast(nullptr, nullptr, nullptr, EstimatedMagnitude, OldValue.GetCurrentValue(), CurrentHealth);

	// 之前没归零、现在归零了
	if (!bOutOfHealth && CurrentHealth <= 0.0f)
	{
		// 广播「生命归零」委托
		OnOutOfHealth.Broadcast(nullptr, nullptr, nullptr, EstimatedMagnitude, OldValue.GetCurrentValue(), CurrentHealth);
	}

	// 更新「是否已归零」标记
	bOutOfHealth = (CurrentHealth <= 0.0f);
}

// 复制回调：MaxHealth 变化时通知 GAS 并广播委托
void ULyraHealthSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	// GAS 的标准 RepNotify 处理宏
	GAMEPLAYATTRIBUTE_REPNOTIFY(ULyraHealthSet, MaxHealth, OldValue);

	// 调用变化回调，但没有发起者
	// 以后可能改成显式 RPC
	// 广播最大生命变化
	OnMaxHealthChanged.Broadcast(nullptr, nullptr, nullptr, GetMaxHealth() - OldValue.GetCurrentValue(), OldValue.GetCurrentValue(), GetMaxHealth());
}

// GE 执行前的拦截：免疫 / 作弊模式下把伤害改成 0
bool ULyraHealthSet::PreGameplayEffectExecute(FGameplayEffectModCallbackData &Data)
{
	// 父类不让执行就返回 false
	if (!Super::PreGameplayEffectExecute(Data))
	{
				// 返回 false
		return false;
	}

	// 处理「即将到来的普通伤害」的修正
	if (Data.EvaluatedData.Attribute == GetDamageAttribute())
	{
		// 只有伤害量大于 0 才处理
		if (Data.EvaluatedData.Magnitude > 0.0f)
		{
			// 是否是「自爆」造成的伤害（看 EffectSpec 的动态资产标签）
			const bool bIsDamageFromSelfDestruct = Data.EffectSpec.GetDynamicAssetTags().HasTagExact(TAG_Gameplay_DamageSelfDestruct);

			// 目标有伤害免疫，且不是自爆
			if (Data.Target.HasMatchingGameplayTag(TAG_Gameplay_DamageImmunity) && !bIsDamageFromSelfDestruct)
			{
				// 不扣血：把伤害量改成 0
				Data.EvaluatedData.Magnitude = 0.0f;
				// 返回 false
				return false;
			}

// 非发布版才编译作弊检查
#if !UE_BUILD_SHIPPING
			// 检查 GodMode 作弊（无限生命在下面处理）
			if (Data.Target.HasMatchingGameplayTag(LyraGameplayTags::Cheat_GodMode) && !bIsDamageFromSelfDestruct)
			{
				// 不扣血：把伤害量改成 0
				Data.EvaluatedData.Magnitude = 0.0f;
				// 返回 false
				return false;
			}
// 非发布版条件编译结束
#endif // #if !UE_BUILD_SHIPPING
		}
	}

	// 记下变化前的当前生命
	HealthBeforeAttributeChange = GetHealth();
	// 记下变化前的最大生命
	MaxHealthBeforeAttributeChange = GetMaxHealth();

	// 允许执行
	return true;
}

// GE 执行后的处理：把 Damage / Healing 折算进 Health 并广播
void ULyraHealthSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	// 先调父类
	Super::PostGameplayEffectExecute(Data);

	// 是否是自爆伤害
	const bool bIsDamageFromSelfDestruct = Data.EffectSpec.GetDynamicAssetTags().HasTagExact(TAG_Gameplay_DamageSelfDestruct);
	// 生命下限，默认 0
	float MinimumHealth = 0.0f;

// 非发布版才编译作弊检查
#if !UE_BUILD_SHIPPING
	// GodMode 与无限生命都能阻止死亡（自爆除外）
	if (!bIsDamageFromSelfDestruct &&
				// 第二个条件：作弊「无限生命」
		(Data.Target.HasMatchingGameplayTag(LyraGameplayTags::Cheat_GodMode) || Data.Target.HasMatchingGameplayTag(LyraGameplayTags::Cheat_UnlimitedHealth) ))
	{
		// 生命下限变成 1（不会归零）
		MinimumHealth = 1.0f;
	}
// 非发布版条件编译结束
#endif // #if !UE_BUILD_SHIPPING

	// 取 Effect 上下文
	const FGameplayEffectContextHandle& EffectContext = Data.EffectSpec.GetEffectContext();
	// 原始发起者
	AActor* Instigator = EffectContext.GetOriginalInstigator();
	// 物理造成者
	AActor* Causer = EffectContext.GetEffectCauser();

	// 处理的是 Damage 属性
	if (Data.EvaluatedData.Attribute == GetDamageAttribute())
	{
		// 发送一条标准化的消息给其他系统
		if (Data.EvaluatedData.Magnitude > 0.0f)
		{
			// 构造消息
			FLyraVerbMessage Message;
			// 消息类型：伤害消息
			Message.Verb = TAG_Lyra_Damage_Message;
			// 发起者：取 Effect 的造成者
			Message.Instigator = Data.EffectSpec.GetEffectContext().GetEffectCauser();
			// 发起者标签：聚合后的源标签
			Message.InstigatorTags = *Data.EffectSpec.CapturedSourceTags.GetAggregatedTags();
			// 目标：本属性集的拥有者 Actor
			Message.Target = GetOwningActor();
			// 目标标签：聚合后的目标标签
			Message.TargetTags = *Data.EffectSpec.CapturedTargetTags.GetAggregatedTags();
			//@TODO: 补全上下文标签，以及任何非能力系统来源 / 发起者标签
			//@TODO: 判断是否属于「敌方击杀 / 自杀 / 队友击杀」等情况
			// 伤害数值
			Message.Magnitude = Data.EvaluatedData.Magnitude;

			// 取玩法消息子系统
			UGameplayMessageSubsystem& MessageSystem = UGameplayMessageSubsystem::Get(GetWorld());
			// 广播这条消息
			MessageSystem.BroadcastMessage(Message.Verb, Message);
		}

		// 把伤害折算成 -Health 再钳制
		SetHealth(FMath::Clamp(GetHealth() - GetDamage(), MinimumHealth, GetMaxHealth()));
		// Damage 这个 Meta 属性用完清零
		SetDamage(0.0f);
	}
	// 处理的是 Healing 属性
	else if (Data.EvaluatedData.Attribute == GetHealingAttribute())
	{
		// 把治疗量折算成 +Health 再钳制
		SetHealth(FMath::Clamp(GetHealth() + GetHealing(), MinimumHealth, GetMaxHealth()));
		// Healing 用完清零
		SetHealing(0.0f);
	}
	// 处理的是 Health 属性本身
	else if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		// 直接钳制，然后走下面的「生命归零」处理
		SetHealth(FMath::Clamp(GetHealth(), MinimumHealth, GetMaxHealth()));
	}
	// 处理的是 MaxHealth 属性
	else if (Data.EvaluatedData.Attribute == GetMaxHealthAttribute())
	{
		// TODO 要钳制当前生命吗？

		// 通知最大生命变化
		OnMaxHealthChanged.Broadcast(Instigator, Causer, &Data.EffectSpec, Data.EvaluatedData.Magnitude, MaxHealthBeforeAttributeChange, GetMaxHealth());
	}

	// 生命真的变了才广播
	if (GetHealth() != HealthBeforeAttributeChange)
	{
		// 广播生命变化 Deleg
		OnHealthChanged.Broadcast(Instigator, Causer, &Data.EffectSpec, Data.EvaluatedData.Magnitude, HealthBeforeAttributeChange, GetHealth());
	}

	// 生命归零且之前没归零
	if ((GetHealth() <= 0.0f) && !bOutOfHealth)
	{
		// 广播生命归零委托
		OnOutOfHealth.Broadcast(Instigator, Causer, &Data.EffectSpec, Data.EvaluatedData.Magnitude, HealthBeforeAttributeChange, GetHealth());
	}

	// 再检查一次生命，防止上面的回调改过它
	bOutOfHealth = (GetHealth() <= 0.0f);
}

// 属性基础值变化前的钳制
void ULyraHealthSet::PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const
{
	// 先调父类
	Super::PreAttributeBaseChange(Attribute, NewValue);

	// 钳制
	ClampAttribute(Attribute, NewValue);
}

// 属性当前值变化前的钳制
void ULyraHealthSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	// 先调父类
	Super::PreAttributeChange(Attribute, NewValue);

	// 钳制
	ClampAttribute(Attribute, NewValue);
}

// 属性变化后的处理
void ULyraHealthSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	// 先调父类
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	// 变的是最大生命
	if (Attribute == GetMaxHealthAttribute())
	{
		// 确保当前生命不超过新的最大生命
		if (GetHealth() > NewValue)
		{
			// 取 Lyra 能力系统组件
			ULyraAbilitySystemComponent* LyraASC = GetLyraAbilitySystemComponent();
			// 必须存在
			check(LyraASC);

			// 用 Override 修饰把当前生命压到新上限
			LyraASC->ApplyModToAttribute(GetHealthAttribute(), EGameplayModOp::Override, NewValue);
		}
	}

	// 之前是归零，现在又不为 0 了
	if (bOutOfHealth && (GetHealth() > 0.0f))
	{
		// 清掉「已归零」标记
		bOutOfHealth = false;
	}
}

// 钳制属性值
void ULyraHealthSet::ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const
{
	// 变的是 Health
	if (Attribute == GetHealthAttribute())
	{
		// 不允许小于 0 或超过最大生命
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
	// 变的是 MaxHealth
	else if (Attribute == GetMaxHealthAttribute())
	{
		// 最大生命不能低于 1
		NewValue = FMath::Max(NewValue, 1.0f);
	}
}
```
---

## 本段新元素

### ① `UE_DECLARE_GAMEPLAY_TAG_EXTERN` / `UE_DEFINE_GAMEPLAY_TAG`（`.h` 14~18 / `.cpp` 15~19）★

```cpp
// .h —— 5 行声明
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_Damage);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_DamageImmunity);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_DamageSelfDestruct);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_FellOutOfWorld);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_Damage_Message);

// .cpp —— 5 行定义（第 2 个实参是标签字符串）
UE_DEFINE_GAMEPLAY_TAG(TAG_Gameplay_Damage, "Gameplay.Damage");
...
UE_DEFINE_GAMEPLAY_TAG(TAG_Lyra_Damage_Message, "Lyra.Damage.Message");
```

```text
★ 全工程第一次出现「原生标签（Native Gameplay Tag）」写法：

| 宏 | 位置 | 作用 |
|---|---|---|
| `UE_DECLARE_GAMEPLAY_TAG_EXTERN(名字)` | .h | 声明一个 FNativeGameplayTag 全局对象 |
| `UE_DEFINE_GAMEPLAY_TAG(名字, "字符串")` | .cpp | 定义它（标签字符串是点分路径） |

├─ include：`#include "NativeGameplayTags.h"`
├─ 为什么用原生标签：不用在 ini 里配置标签，C++ 直接定义，启动时自动注册
├─ ★ 5 个标签字符串（照抄别改）：
│   ├─ "Gameplay.Damage"
│   ├─ "Gameplay.DamageImmunity"
│   ├─ "Gameplay.Damage.SelfDestruct"
│   ├─ "Gameplay.Damage.FellOutOfWorld"
│   └─ "Lyra.Damage.Message"
└─ ★ 注意 .cpp 第 15~19 行**没有上方注释**（源项目也没有）—— 注释版里我按条补了说明
```

### ② `mutable FLyraAttributeEvent` 成员（`.h` 44 / 47 / 50）★

```cpp
mutable FLyraAttributeEvent OnHealthChanged;
mutable FLyraAttributeEvent OnMaxHealthChanged;
mutable FLyraAttributeEvent OnOutOfHealth;
```

```text
★ 为什么带 `mutable`：委托要在 const 成员函数（如 PostAttributeChange）里也能广播

├─ 类型 `FLyraAttributeEvent` 来自 S10 01 号的 `DECLARE_MULTICAST_DELEGATE_SixParams`
├─ 三个委托分别对应：生命变化 / 最大生命变化 / 生命归零
└─ ★ 这 3 个成员**不是 UPROPERTY**（纯 C++ 多播委托）
```

### ③ `PreGameplayEffectExecute` / `PostGameplayEffectExecute`（`.h` 60~61 / `.cpp` 68 / 108）★

```cpp
virtual bool PreGameplayEffectExecute(FGameplayEffectModCallbackData& Data) override;
virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
```

```text
★ GAS 的两个「Effect 钩子」：

├─ PreGameplayEffectExecute（.cpp 68~106）
│   ├─ 拦截：目标有 TAG_Gameplay_DamageImmunity → 伤害改 0、return false
│   ├─ 作弊：Cheat_GodMode（`#if !UE_BUILD_SHIPPING` 包着）→ 同上
│   └─ 记下 HealthBeforeAttributeChange / MaxHealthBeforeAttributeChange
│
└─ PostGameplayEffectExecute（.cpp 108~183）
    ├─ 取 EffectContext → Instigator / Causer
    ├─ 处理 Damage：发 FLyraVerbMessage（走 UGameplayMessageSubsystem::BroadcastMessage）
    │   然后 SetHealth(Clamp(Health - Damage, MinimumHealth, MaxHealth))、SetDamage(0)
    ├─ 处理 Healing：SetHealth(Clamp(Health + Healing, ...))、SetHealing(0)
    ├─ 处理 Health：直接 Clamp
    ├─ 处理 MaxHealth：广播 OnMaxHealthChanged
    ├─ 最后：生命真的变了广播 OnHealthChanged；≤0 且未归零广播 OnOutOfHealth
    └─ bOutOfHealth = (GetHealth() <= 0.0f)
```

### ④ `PreAttributeBaseChange` / `PreAttributeChange` / `PostAttributeChange`（`.h` 63~65 / `.cpp` 185~219）★

```cpp
virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
```

```text
★ 三个「属性变化钩子」：

| 钩子 | 时机 | 本文件做什么 |
|---|---|---|
| `PreAttributeBaseChange` | 基础值变之前（const） | 调 ClampAttribute |
| `PreAttributeChange` | 当前值变之前 | 调 ClampAttribute |
| `PostAttributeChange` | 值变之后 | MaxHealth 变小时把 Health 也压到新上限（ApplyModToAttribute Override）；生命回升清 bOutOfHealth |

├─ ★ `.h` 63 行那个**带 `const`**（另外两个不带）
├─ 第 211 行 `LyraASC->ApplyModToAttribute(GetHealthAttribute(), EGameplayModOp::Override, NewValue);`
└─ ★ `ClampAttribute` 也带 `const`（.h 67）
```

### ⑤ `ClampAttribute`（`.cpp` 221~233）

```cpp
void ULyraHealthSet::ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const
{
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
	else if (Attribute == GetMaxHealthAttribute())
	{
		NewValue = FMath::Max(NewValue, 1.0f);
	}
}
```

```text
├─ Health：钳到 [0, MaxHealth]
├─ MaxHealth：至少 1（FMath::Max(NewValue, 1.0f)）
└─ 注意形参是 `float& NewValue`（引用，直接改调用方的值）
```

### ⑥ `FGameplayAttributeData` 的两个 Meta Attribute（`.h` 91~96）

```cpp
UPROPERTY(BlueprintReadOnly, Category="Lyra|Health", Meta=(AllowPrivateAccess=true))
FGameplayAttributeData Healing;

UPROPERTY(BlueprintReadOnly, Category="Lyra|Health", Meta=(HideFromModifiers, AllowPrivateAccess=true))
FGameplayAttributeData Damage;
```

```text
★ 与 02 号 CombatSet 的「状态型属性」不同，这两个是「Meta 属性」：

├─ Healing（治疗量）/ Damage（伤害量）只作为「一次性输入」，用完在 PostExecute 里清零
├─ ★ `Meta=(HideFromModifiers, AllowPrivateAccess=true)` —— **等号两边无空格**
│   （对比第 72 / 76 行的 `ReplicatedUsing = OnRep_Health` **有空格**）
├─ ★ 第 72 行还有 `HideFromModifiers`：Health 对修饰器隐藏（只有执行能改）
└─ ★ `.h` 91 / 95 的 `UPROPERTY(BlueprintReadOnly, Category="Lyra|Health", Meta=(...))` 是**无空格**版
```

### ⑦ 构造函数初始值（`.cpp` 21~28）

```cpp
ULyraHealthSet::ULyraHealthSet()
	: Health(100.0f)
	, MaxHealth(100.0f)
{
	bOutOfHealth = false;
	MaxHealthBeforeAttributeChange = 0.0f;
	HealthBeforeAttributeChange = 0.0f;
}
```

- 生命 / 最大生命默认 **100**
- 三个标记 / 快照清零

### ⑧ `COND_None`（`.cpp` 34~35）

```cpp
DOREPLIFETIME_CONDITION_NOTIFY(ULyraHealthSet, Health, COND_None, REPNOTIFY_Always);
```

- 对比 02 号的 `COND_OwnerOnly`（只给拥有者）—— 这里是 **`COND_None`**（复制给所有人）

### ⑨ `.cpp` 第 48 行是**一个 Tab 的空白行**（`'\t'`）

```text
源文件第 48 行：`'\t'`   ← 不是空行，是一个 Tab
```

★ 注释版原样保留。

### ⑩ `.h` 第 82 / 87 行**行尾有空格**（源项目原文）

```text
.h 第 82 行：`... before any changes `  ← 行尾一个空格
.h 第 87 行：`... aren't 'stateful' below `  ← 行尾一个空格
```

### ⑪ `#if !UE_BUILD_SHIPPING` 两处（`.cpp` 89 / 115）

```cpp
#if !UE_BUILD_SHIPPING
	if (Data.Target.HasMatchingGameplayTag(LyraGameplayTags::Cheat_GodMode) && !bIsDamageFromSelfDestruct)
	{ ... }
#endif // #if !UE_BUILD_SHIPPING
```

```text
├─ 两处都是「非发布版才编译作弊判断」：GodMode / UnlimitedHealth
├─ ★ 第 89 / 115 行的 `#if` 有缩进/顶格吗 → 顶格写
└─ `#endif` 后面都带注释 `// #if !UE_BUILD_SHIPPING`（源项目原文）
```

### ⑫ `FLyraVerbMessage` 广播（`.cpp` 133~144）

```cpp
FLyraVerbMessage Message;
Message.Verb = TAG_Lyra_Damage_Message;
Message.Instigator = Data.EffectSpec.GetEffectContext().GetEffectCauser();
Message.InstigatorTags = *Data.EffectSpec.CapturedSourceTags.GetAggregatedTags();
Message.Target = GetOwningActor();
Message.TargetTags = *Data.EffectSpec.CapturedTargetTags.GetAggregatedTags();
Message.Magnitude = Data.EvaluatedData.Magnitude;

UGameplayMessageSubsystem& MessageSystem = UGameplayMessageSubsystem::Get(GetWorld());
MessageSystem.BroadcastMessage(Message.Verb, Message);
```

```text
├─ FLyraVerbMessage 来自 S06 第 9 轮（Messages/LyraVerbMessage.h）
├─ UGameplayMessageSubsystem 来自 S01 插件（GameplayMessageRouter）
├─ ★ `*Data.EffectSpec.CapturedSourceTags.GetAggregatedTags()` —— 解引用成 FGameplayTagContainer
└─ 广播后其他系统可监听这条「伤害消息」
```

### ⑬ `OnRep_Health` / `OnRep_MaxHealth` 广播委托（`.cpp` 38~66）

```cpp
const float CurrentHealth = GetHealth();
const float EstimatedMagnitude = CurrentHealth - OldValue.GetCurrentValue();
OnHealthChanged.Broadcast(nullptr, nullptr, nullptr, EstimatedMagnitude, OldValue.GetCurrentValue(), CurrentHealth);
if (!bOutOfHealth && CurrentHealth <= 0.0f)
{
	OnOutOfHealth.Broadcast(nullptr, nullptr, nullptr, EstimatedMagnitude, OldValue.GetCurrentValue(), CurrentHealth);
}
bOutOfHealth = (CurrentHealth <= 0.0f);
```

```text
├─ 客户端收到复制值时代替「服务器执行」广播委托
├─ ★ 前三个实参传 `nullptr`（没有 Instigator / Causer / EffectSpec）
├─ ★ `OldValue.GetCurrentValue()` 取旧值
└─ 同步更新 bOutOfHealth 标记
```

---

## 敲完自查

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 97 行 / 含注释 136 行 |
| `.cpp` 行数 | 代码 234 行 / 含注释 327 行 |
| `.h` 14~18 行 | 5 行 `UE_DECLARE_GAMEPLAY_TAG_EXTERN` |
| `.cpp` 15~19 行 | 5 行 `UE_DEFINE_GAMEPLAY_TAG`（字符串：`"Gameplay.Damage"` … `"Lyra.Damage.Message"`） |
| `.h` 29 行 | `UCLASS(BlueprintType)`；`.h` 30 行 `class ULyraHealthSet : public ULyraAttributeSet` |
| `.h` 38~41 行 | 四个 `ATTRIBUTE_ACCESSORS`（Health / MaxHealth / Healing / Damage） |
| `.h` 44 / 47 / 50 行 | `mutable FLyraAttributeEvent` ×3 |
| `.h` 60 / 61 行 | `PreGameplayEffectExecute` / `PostGameplayEffectExecute` override |
| `.h` **63** 行 | `PreAttributeBaseChange(...) const override` —— **带 const** |
| `.h` 67 行 | `void ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const;` |
| `.h` **82 / 87** 行 | 行尾各有**一个空格**（源项目原文） |
| `.h` **86~88** 行 | 3 行块注释已译中文（内含 `-------------------` 分隔线） |
| `.h` 91 / 95 行 | `Meta=(HideFromModifiers, AllowPrivateAccess=true)` —— **等号两边无空格** |
| `.cpp` **48** 行 | **一个 Tab 的空白行**（`'\t'`） |
| `.cpp` 21~24 行 | `: Health(100.0f)` / `, MaxHealth(100.0f)` |
| `.cpp` 34~35 行 | `DOREPLIFETIME_CONDITION_NOTIFY(..., COND_None, REPNOTIFY_Always)` |
| `.cpp` 89 / 115 行 | `#if !UE_BUILD_SHIPPING` …… `#endif // #if !UE_BUILD_SHIPPING` |
| `.cpp` 139~140 行 | 两行 `//@TODO:` 已译中文 |
| `.cpp` 148 / 154 / 160 行 | `SetHealth(FMath::Clamp(...))` 三处 |
| `.cpp` 211 行 | `LyraASC->ApplyModToAttribute(GetHealthAttribute(), EGameplayModOp::Override, NewValue);` |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.h:1-97`
- `E:\ue5\LyraStarterGame\Source\LyraGame\AbilitySystem\Attributes\LyraHealthSet.cpp:1-234`
- `UAttributeSet` / `FGameplayAttributeData` / `GAMEPLAYATTRIBUTE_REPNOTIFY`：`AbilitySystemComponent.h`
- `FGameplayEffectModCallbackData`：`GameplayEffectExtension.h`
- `FLyraVerbMessage`：**S06 第 9 轮**；`UGameplayMessageSubsystem`：**S01 插件**
- `LyraGameplayTags::Cheat_GodMode` / `Cheat_UnlimitedHealth`：**S00 已建**
- `ULyraAbilitySystemComponent`：**S10 第 14 轮才建**（`.cpp` 第 7 行无条件 include → 现在编不过）