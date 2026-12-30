// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "GameFramework/GameMode.h"
#include "ModularGameMode.generated.h"

// 为基础游戏模式指定能接收功能组件的父类。
UCLASS(MinimalAPI, Blueprintable)
class AModularGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	// 引擎提供初始化器，构造函数设置四个默认类型。
	MODULARGAMEPLAYACTORS_API AModularGameModeBase(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
