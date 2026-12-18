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