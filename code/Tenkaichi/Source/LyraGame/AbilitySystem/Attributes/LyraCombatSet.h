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