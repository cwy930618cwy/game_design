// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Components/GameFrameworkInitStateInterface.h"
#include "Components/PawnComponent.h"
#include "Character/LyraPawnData.h"
#include "LyraPawnExtensionComponent.generated.h"

// 角色的初始化协调者，等待所有参与者的数据都可用后再推进。
UCLASS(BlueprintType)
class LYRAGAME_API ULyraPawnExtensionComponent : public UPawnComponent, public IGameFrameworkInitStateInterface
{
	GENERATED_BODY()

public:
	// 引擎传入组件初始化器，无需每帧轮询。
	ULyraPawnExtensionComponent(const FObjectInitializer& ObjectInitializer);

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

	// 传入任意 Actor，返回该对象已有的角色扩展组件，找不到时返回空。
	UFUNCTION(BlueprintPure, Category="Lyra|Pawn")
	static ULyraPawnExtensionComponent* FindPawnExtensionComponent(const AActor* Actor);

	// 调用方指定需要的数据类型，读取当前角色配置，类型不符时返回空。
	template<class T>
	const T* GetPawnData() const { return Cast<T>(PawnData); }

	// 由生成角色的服务端传入配置，同一角色只接受一次有效赋值。
	void SetPawnData(const ULyraPawnData* InPawnData);
	// 接管、失去控制器或收到控制器同步后调用。
	void HandleControllerChanged();
	// 玩家状态到达客户端后调用。
	void HandlePlayerStateReplicated();
	// 引擎完成玩家输入组件的创建后调用。
	void SetupPlayerInputComponent();

protected:
	// 组件注册时向初始化系统登记。
	virtual void OnRegister() override;
	// 开始游戏时订阅其他组件的状态变化。
	virtual void BeginPlay() override;
	// 离场时撤销登记，离场原因由引擎传入。
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// 客户端收到角色数据时继续推进初始化。
	UFUNCTION()
	void OnRep_PawnData();

	// 数据资产由角色模板或生成端提供，蓝图子类可以继承同一配置。
	UPROPERTY(EditAnywhere, ReplicatedUsing=OnRep_PawnData, Category="Lyra|Pawn")
	TObjectPtr<const ULyraPawnData> PawnData;
};
