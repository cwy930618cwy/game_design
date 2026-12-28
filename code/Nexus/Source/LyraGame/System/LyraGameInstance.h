// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "CommonGameInstance.h"
#include "LyraGameInstance.generated.h"

// 一次游戏会话共用的游戏实例，负责定义各角色组件的准备顺序。
UCLASS(MinimalAPI, Config=Game)
class ULyraGameInstance : public UCommonGameInstance
{
	GENERATED_BODY()

public:
	// 引擎在启动游戏时调用，在生成角色前注册四个状态。
	LYRAGAME_API virtual void Init() override;
};
