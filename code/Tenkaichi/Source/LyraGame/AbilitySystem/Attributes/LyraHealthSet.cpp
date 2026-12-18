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