// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入标签容器；FGameplayTagContainer 在这里
#include "GameplayTagContainer.h"
// 引入物理材质基类；UPhysicalMaterial 在这里
#include "PhysicalMaterials/PhysicalMaterial.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，且名字必须与文件名一致
#include "PhysicalMaterialWithTags.generated.h"

// 前置声明 UObject；第 23 行的 FObjectInitializer 间接用到，这里无需完整定义
class UObject;

// ★ 源项目残留：这段块注释写的是 ULyraWeaponInstance（武器实例），不是本类
// 原文：A piece of equipment representing a weapon spawned and applied to a pawn
// 译文：一件装备，表示一把已被生成并应用到 Pawn 上的武器
// 铁律：源项目细节原样保留，不修正这个注释错误
/**
 * ULyraWeaponInstance
 *
 * A piece of equipment representing a weapon spawned and applied to a pawn
 */
// 声明这是一个 UCLASS；让 UHT 为它生成反射代码
UCLASS()
// 定义带标签的物理材质类；继承 UPhysicalMaterial
class UPhysicalMaterialWithTags : public UPhysicalMaterial
{
	// UHT 生成的样板代码；每个 UCLASS 必须写，负责构造函数、反射注册等
	GENERATED_BODY()

public:
	// 构造函数；默认参数让 new 时能自动拿到 FObjectInitializer
	UPhysicalMaterialWithTags(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 本物理材质的标签容器；游戏代码用它判断「这是什么材质」
	// 可在编辑器任意处编辑，蓝图只读
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=PhysicalProperties)
	FGameplayTagContainer Tags;
};