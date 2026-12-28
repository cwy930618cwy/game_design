// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Components/GameFrameworkInitStateInterface.h"
#include "Components/PawnComponent.h"
#include "GameFeatures/GameFeatureAction_AddInputContextMapping.h"
#include "LyraHeroComponent.generated.h"

// 输入系统提供的动作值，移动和视角都使用二维向量。
struct FInputActionValue;

// 由英雄蓝图添加，负责本地玩家的移动和观察输入。
UCLASS(Blueprintable, Meta=(BlueprintSpawnableComponent))
class LYRAGAME_API ULyraHeroComponent : public UPawnComponent, public IGameFrameworkInitStateInterface
{
	GENERATED_BODY()

public:
	// 引擎传入组件初始化器，无需每帧轮询。
	ULyraHeroComponent(const FObjectInitializer& ObjectInitializer);

	// 组件管理器用这个名字区分同一角色上的各项功能。
	static const FName NAME_ActorFeatureName;
	// 返回本组件登记的功能名。
	virtual FName GetFeatureName() const override { return NAME_ActorFeatureName; }
	// 管理器传来当前状态和目标状态，返回依赖是否已经满足。
	virtual bool CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const override;
	// 其他组件进入新状态时，Params 提供功能名和新状态。
	virtual void OnActorInitStateChanged(const FActorInitStateChangedParams& Params) override;
	// 按游戏实例登记的顺序，前进到当前能到达的最远状态。
	virtual void CheckDefaultInitialization() override;

	// 本地按键绑定完成后发给控制器与角色的扩展事件名。
	static const FName NAME_BindInputsNow;
	// 管理器确认状态变化后，在数据初始化阶段绑定本地输入。
	virtual void HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) override;
	// 返回英雄组件是否已完成第一轮输入绑定。
	bool IsReadyToBindInputs() const { return bReadyToBindInputs; }

protected:
	// 组件注册时向初始化系统登记。
	virtual void OnRegister() override;
	// 开始游戏时订阅其他组件的状态变化。
	virtual void BeginPlay() override;
	// 离场时撤销登记，离场原因由引擎传入。
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// 引擎创建的玩家输入组件负责保存绑定，英雄组件提供回调。
	virtual void InitializePlayerInput(UInputComponent* PlayerInputComponent);
	// 读取动作值的左右和前后分量，沿控制器的水平方向移动。
	void Input_Move(const FInputActionValue& InputActionValue);
	// 读取鼠标每帧的水平和垂直增量，更新控制器朝向。
	void Input_LookMouse(const FInputActionValue& InputActionValue);
	// 读取摇杆的方向和幅度，按时间换算转角。
	void Input_LookStick(const FInputActionValue& InputActionValue);

	// 英雄蓝图提供默认映射，每一项包含一个映射资产及优先级。
	UPROPERTY(EditAnywhere, Category="Input")
	TArray<FInputMappingContextAndPriority> DefaultInputMappings;

	// 输入绑定完成后置为真，供扩展功能查询。
	bool bReadyToBindInputs = false;
};
