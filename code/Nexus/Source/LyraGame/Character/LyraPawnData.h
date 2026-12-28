// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Engine/DataAsset.h"
#include "LyraPawnData.generated.h"

// 具体的按键动作由输入配置保存。
class ULyraInputConfig;

// 描述一种 Pawn 的只读配置，让各角色可以共享同一份输入定义。
UCLASS(BlueprintType, Const, Meta=(DisplayName="Lyra Pawn Data"))
class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// 由数据资产指定要生成的 Pawn 类型，通常是角色蓝图。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Lyra|Pawn")
	TSubclassOf<APawn> PawnClass;

	// 由数据资产指定玩家输入配置，英雄组件在初始化时读取。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Lyra|Input")
	TObjectPtr<ULyraInputConfig> InputConfig;
};
