// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致类重复定义
#pragma once

// 引入数据资产基类；UPrimaryDataAsset 在这里
#include "Engine/DataAsset.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraPawnData.generated.h"

// 前置声明引擎的 Pawn 基类；第 35 行 TSubclassOf<APawn> 的模板参数
class APawn;
// // 前置声明能力集；第 39 行 TArray<TObjectPtr<ULyraAbilitySet>> 的模板参数
// class ULyraAbilitySet;
// // 前置声明能力标签关系映射；第 43 行 TObjectPtr 的目标类型
// class ULyraAbilityTagRelationshipMapping;
// // 前置声明相机模式；第 51 行 TSubclassOf<ULyraCameraMode> 的模板参数
// class ULyraCameraMode;
// // 前置声明输入配置；第 47 行 TObjectPtr 的目标类型
// class ULyraInputConfig;
// 前置声明 UObject；源项目原文如此，本文件不需要它的完整定义
class UObject;


// ULyraPawnData
// 不可变的 Pawn 配数据资产
// ★ 源项目原文：Non-mutable data asset that contains properties used to define a pawn.
/**
 * ULyraPawnData
 *
 *	Non-mutable data asset that contains properties used to define a pawn.
 */
// 声明 UCLASS；★ BlueprintType 让蓝图能当变量类型、Const 让属性只读、Meta 指定编辑器显示名与提示
UCLASS(BlueprintType, Const, Meta = (DisplayName = "Lyra Pawn Data", ShortTooltip = "Data asset used to define a Pawn."))
// ★ LYRAGAME_API 是模块导出宏，让别的模块能链接本类；前 4 个文件都没有它
class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:

	// 构造函数；★ 带 ObjectInitializer，必须原样交给 Super
	ULyraPawnData(const FObjectInitializer& ObjectInitializer);

public:

	// 本 Pawn 要生成的类；正常应派生自 ALyraPawn 或 ALyraCharacter
	// 只能在类默认值改，蓝图只读，归到 Lyra|Pawn 分组
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Pawn")
	TSubclassOf<APawn> PawnClass;

	// 授予本 Pawn 能力系统的一组能力集；数组里每个元素都是一个能力集合资产
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Abilities")
	// TArray<TObjectPtr<ULyraAbilitySet>> AbilitySets;

	// // 本 Pawn 的能力标签关系映射；决定哪个标签会阻塞哪个能力
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Abilities")
	// TObjectPtr<ULyraAbilityTagRelationshipMapping> TagRelationshipMapping;

	// // 玩家控制的 Pawn 用它创建输入映射、绑定输入动作
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Input")
	// TObjectPtr<ULyraInputConfig> InputConfig;

	// // 玩家控制的 Pawn 的默认相机模式
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lyra|Camera")
	// TSubclassOf<ULyraCameraMode> DefaultCameraMode;
};