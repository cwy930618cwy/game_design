// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraCombatSet.h"

// 引入属性集基类头（带 AbilitySystem/Attributes/ 前缀 —— 源项目原文）
#include "AbilitySystem/Attributes/LyraAttributeSet.h"
// 引入网络头；DOREPLIFETIME_CONDITION_NOTIFY 需要
#include "Net/UnrealNetwork.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraCombatSet)

// 前置声明生命周期属性
class FLifetimeProperty;


// 构造函数：初始化列表里把两个属性都清成 0
ULyraCombatSet::ULyraCombatSet()
	// 初始化列表 1：BaseDamage 初值 0
	: BaseDamage(0.0f)
	// 初始化列表 2：BaseHeal 初值 0
	, BaseHeal(0.0f)
{
}

// 网络复制属性登记
void ULyraCombatSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	// 先调父类
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// BaseDamage 只复制给拥有者，且每次都触发 RepNotify
	DOREPLIFETIME_CONDITION_NOTIFY(ULyraCombatSet, BaseDamage, COND_OwnerOnly, REPNOTIFY_Always);
	// BaseHeal 同上
	DOREPLIFETIME_CONDITION_NOTIFY(ULyraCombatSet, BaseHeal, COND_OwnerOnly, REPNOTIFY_Always);
}

// 复制回调：BaseDamage 变化时通知 GAS
void ULyraCombatSet::OnRep_BaseDamage(const FGameplayAttributeData& OldValue)
{
	// GAS 的标准 RepNotify 处理宏
	GAMEPLAYATTRIBUTE_REPNOTIFY(ULyraCombatSet, BaseDamage, OldValue);
}

// 复制回调：BaseHeal 变化时通知 GAS
void ULyraCombatSet::OnRep_BaseHeal(const FGameplayAttributeData& OldValue)
{
	// GAS 的标准 RepNotify 处理宏
	GAMEPLAYATTRIBUTE_REPNOTIFY(ULyraCombatSet, BaseHeal, OldValue);
}