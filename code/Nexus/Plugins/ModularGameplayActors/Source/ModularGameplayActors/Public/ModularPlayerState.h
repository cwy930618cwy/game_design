// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "GameFramework/PlayerState.h"
#include "ModularPlayerState.generated.h"

// 让每位玩家的 PlayerState 可以接收功能组件。
UCLASS(MinimalAPI, Blueprintable)
class AModularPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	// 引擎初始化组件前登记当前接收者。无参数，无返回值。
	MODULARGAMEPLAYACTORS_API virtual void PreInitializeComponents() override;

	// 开局通知扩展系统当前对象已就绪。无参数，无返回值。
	MODULARGAMEPLAYACTORS_API virtual void BeginPlay() override;

	// 离场前撤销登记，EndPlayReason 是引擎提供的离场原因。无返回值。
	MODULARGAMEPLAYACTORS_API virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// 玩家状态重置时同步重置它的组件。无参数，无返回值。
	MODULARGAMEPLAYACTORS_API virtual void Reset() override;
};
