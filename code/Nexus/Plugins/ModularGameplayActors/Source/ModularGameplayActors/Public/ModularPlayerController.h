// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "GameFramework/PlayerController.h"
#include "ModularPlayerController.generated.h"

// 让每个玩家控制器可以接收功能组件。
UCLASS(MinimalAPI, Blueprintable)
class AModularPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	// 引擎初始化组件前登记当前接收者。无参数，无返回值。
	MODULARGAMEPLAYACTORS_API virtual void PreInitializeComponents() override;

	// 离场前撤销登记，EndPlayReason 是引擎提供的离场原因。无返回值。
	MODULARGAMEPLAYACTORS_API virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// 分配玩家后通知控制器组件。无参数，无返回值。
	MODULARGAMEPLAYACTORS_API virtual void ReceivedPlayer() override;

	// 由引擎传入本帧秒数 DeltaTime，转发给控制器组件。无返回值。
	MODULARGAMEPLAYACTORS_API virtual void PlayerTick(float DeltaTime) override;
};
