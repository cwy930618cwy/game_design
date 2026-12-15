// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止重复定义
#pragma once

// 引入接口基础设施；UInterface 与两个 GENERATED_*INTERFACE_BODY 宏都在这里
#include "UObject/Interface.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraAbilitySourceInterface.generated.h"

// 前置声明 UObject；源项目原文保留（Interface.h 其实已经带进来了）
class UObject;
// 前置声明物理材质；第 35 行形参 const UPhysicalMaterial* 只用指针，前置声明够
class UPhysicalMaterial;
// 前置声明标签容器；第 33/35 行形参 const FGameplayTagContainer* 只用指针
// ★ 注意用的是 struct 关键字 —— FGameplayTagContainer 是 USTRUCT 不是 UCLASS
struct FGameplayTagContainer;

/**
 * 任何「作为技能计算来源」的东西都要实现的基接口
 */
// 声明这是一个 UINTERFACE；空括号表示不额外加说明符
UINTERFACE()
// ★ U 开头的壳类：唯一作用是给 UHT 一个地方生成反射数据，本身不承载虚函数
// ★ 必须继承 UInterface
class ULyraAbilitySourceInterface : public UInterface
{
	// ★ U 类专用宏；写成 GENERATED_BODY() 或 GENERATED_IINTERFACE_BODY() 都编译报错
	GENERATED_UINTERFACE_BODY()
};

// ★ I 开头的本体类：不继承任何东西，纯虚函数都在这里
// ★ 类名与上面的 U 类只差第一个字母，其余必须完全一致，否则 UHT 报错
class ILyraAbilitySourceInterface
{
	// ★ I 类专用宏；与上面的 UINTERFACE_BODY 职责不同，不能互换
	GENERATED_IINTERFACE_BODY()

	/**
	 * 计算「距离衰减」的乘数
	 * 
	 * @param Distance		来源到目标的距离，用于技能计算（枪械就是子弹飞过的距离等）
	 * @param SourceTags	来源方聚合标签
	 * @param TargetTags	目标身上当前的聚合标签
	 * 
	 * @return 因距离而施加到基础属性值上的乘数（1.0 = 不衰减）
	 */
	// 纯虚函数：本类不给实现，派生类必须实现
	// ★ = 0 表示纯虚 → ILyraAbilitySourceInterface 不能实例化
	// ★ 两个标签形参默认 nullptr：很多场景不关心标签，可以不传
	// ★ 末尾 const：不修改自身状态
	virtual float GetDistanceAttenuation(float Distance, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr) const = 0;

	// 计算「物理材质衰减」的乘数；打在不同材质上伤害不同（如防弹材料 0.4）
	// ★ 同样纯虚 = 0，同样默认 nullptr，同样 const
	virtual float GetPhysicalMaterialAttenuation(const UPhysicalMaterial* PhysicalMaterial, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr) const = 0;
};