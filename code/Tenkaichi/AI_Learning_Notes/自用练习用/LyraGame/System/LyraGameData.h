// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入数据资产基类；UPrimaryDataAsset 在这里
#include "Engine/DataAsset.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraGameData.generated.h"

// 前置声明 GE 类；三个 TSoftClassPtr 模板参数要用
class UGameplayEffect;
// 前置声明 UObject；UPrimaryDataAsset 间接用到，这里不需要完整定义
class UObject;

// ULyraGameData
// 不可变的全局游戏数据资产
// ★ 源项目原文：Non-mutable data asset that contains global game data.
/**
 * ULyraGameData
 *
 *	Non-mutable data asset that contains global game data.
 */
// 声明 UCLASS；三个参数含义见下方「本段新元素」
UCLASS(BlueprintType, Const, Meta = (DisplayName = "Lyra Game Data", ShortTooltip = "Data asset containing global game data."))
// 全局游戏数据资产类；继承 UPrimaryDataAsset
class ULyraGameData : public UPrimaryDataAsset
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:

	// 构造函数；实现在 .cpp（空实现）
	ULyraGameData();

	// 返回已加载的游戏数据；实现在 .cpp，转发给 ULyraAssetManager
	// static const ULyraGameData& Get();

public:

	// 施加伤害用的 GE；用 SetByCaller 传递伤害数值
	UPROPERTY(EditDefaultsOnly, Category = "Default Gameplay Effects", meta = (DisplayName = "Damage Gameplay Effect (SetByCaller)"))
	TSoftClassPtr<UGameplayEffect> DamageGameplayEffect_SetByCaller;

	// 施加治疗用的 GE；用 SetByCaller 传递治疗数值
	UPROPERTY(EditDefaultsOnly, Category = "Default Gameplay Effects", meta = (DisplayName = "Heal Gameplay Effect (SetByCaller)"))
	TSoftClassPtr<UGameplayEffect> HealGameplayEffect_SetByCaller;

	// 增删动态标签用的 GE
	UPROPERTY(EditDefaultsOnly, Category = "Default Gameplay Effects")
	TSoftClassPtr<UGameplayEffect> DynamicTagGameplayEffect;
};