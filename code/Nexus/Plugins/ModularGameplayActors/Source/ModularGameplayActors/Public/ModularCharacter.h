// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "GameFramework/Character.h"
#include "ModularCharacter.generated.h"

// 让角色可以接收 Game Feature 插件动态添加的组件。
UCLASS(MinimalAPI, Blueprintable)
class AModularCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// 引擎初始化组件前，把角色登记为组件接收者。
	MODULARGAMEPLAYACTORS_API virtual void PreInitializeComponents() override;

	// 开始游戏时通知扩展系统，角色已经就绪。
	MODULARGAMEPLAYACTORS_API virtual void BeginPlay() override;

	// 引擎传入离场原因，离场前撤销登记。
	MODULARGAMEPLAYACTORS_API virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
};
