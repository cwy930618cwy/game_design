// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "GameFramework/Pawn.h"
#include "ModularPawn.generated.h"

// 为未指定具体角色的模块化游戏模式提供默认 Pawn。
UCLASS(MinimalAPI, Blueprintable)
class AModularPawn : public APawn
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
