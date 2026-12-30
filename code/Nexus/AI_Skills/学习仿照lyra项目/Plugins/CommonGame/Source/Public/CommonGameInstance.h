// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Engine/GameInstance.h"
#include "CommonGameInstance.generated.h"

// Lyra 游戏实例的通用父类。当前阶段只保留构造入口。
UCLASS(MinimalAPI, Abstract, Config=Game)
class UCommonGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	// 引擎提供对象初始化器，继续交给游戏实例基类。
	COMMONGAME_API UCommonGameInstance(const FObjectInitializer& ObjectInitializer);
};
