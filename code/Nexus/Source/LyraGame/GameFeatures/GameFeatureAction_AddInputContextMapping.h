// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "CoreMinimal.h"
#include "GameFeatureAction_AddInputContextMapping.generated.h"

// 保存按键到输入动作的映射资产。
class UInputMappingContext;

// Lyra 英雄组件与输入映射功能共用的数据结构。本阶段只引入映射配置。
USTRUCT()
struct FInputMappingContextAndPriority
{
	GENERATED_BODY()

	// 蓝图中选定的按键映射，初始化本地玩家时加载。
	UPROPERTY(EditAnywhere, Category="Input", meta=(AssetBundles="Client,Server"))
	TSoftObjectPtr<UInputMappingContext> InputMapping;

	// 数值越大，多个映射同时匹配时优先级越高。
	UPROPERTY(EditAnywhere, Category="Input")
	int32 Priority = 0;

	// 是否将这份映射登记到玩家输入设置。
	UPROPERTY(EditAnywhere, Category="Input")
	bool bRegisterWithSettings = true;
};
