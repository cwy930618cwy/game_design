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