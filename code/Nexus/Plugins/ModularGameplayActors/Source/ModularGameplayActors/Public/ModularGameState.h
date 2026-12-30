// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "GameFramework/GameState.h"
#include "ModularGameState.generated.h"

// 让每局的 GameState 可以接收功能组件。
UCLASS(MinimalAPI, Blueprintable)
class AModularGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	// 引擎初始化组件前登记当前接收者。无参数，无返回值。
	MODULARGAMEPLAYACTORS_API virtual void PreInitializeComponents() override;

	// 开局通知扩展系统当前对象已就绪。无参数，无返回值。
	MODULARGAMEPLAYACTORS_API virtual void BeginPlay() override;

	// 离场前撤销登记，EndPlayReason 是引擎提供的离场原因。无返回值。
	MODULARGAMEPLAYACTORS_API virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
};
