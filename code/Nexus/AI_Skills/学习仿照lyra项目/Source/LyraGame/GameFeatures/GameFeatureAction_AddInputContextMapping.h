// 版权归 Epic Games 所有，保留所有权利。
// 同一个编译单元里只展开一次。
#pragma once

// 提供 UE 基础类型。
#include "CoreMinimal.h"
// 反射工具生成，必须是本文件最后一条 include。
#include "GameFeatureAction_AddInputContextMapping.generated.h"

// 下面只需要保存映射资产的软引用，先声明类型。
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
