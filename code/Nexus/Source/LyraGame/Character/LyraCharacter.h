// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "ModularCharacter.h"
#include "LyraCharacter.generated.h"

// 角色相机由构造函数创建。
class ULyraCameraComponent;
// 角色扩展组件负责协调初始化。
class ULyraPawnExtensionComponent;

// 通用角色父类负责组装组件和转发事件，新行为优先放进可复用的组件。
UCLASS(MinimalAPI, Config=Game, Meta=(ShortTooltip="包含移动、碰撞、相机和角色扩展的基础角色。"))
class ALyraCharacter : public AModularCharacter
{
	GENERATED_BODY()

public:
	// 引擎传入初始化器，在父类创建默认组件之前指定移动组件类型。
	LYRAGAME_API ALyraCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 由角色行为调用，在蹲下和起身之间切换。
	LYRAGAME_API void ToggleCrouch();

protected:
	// 新控制器接管角色，通知扩展组件重新检查准备条件。
	virtual void PossessedBy(AController* NewController) override;
	// 控制器离开时也要通知扩展组件。
	virtual void UnPossessed() override;
	// 客户端收到控制器更新时转发通知。
	virtual void OnRep_Controller() override;
	// 客户端收到玩家状态时转发通知。
	virtual void OnRep_PlayerState() override;
	// 引擎传入当前玩家的输入组件，实际输入由英雄组件绑定。
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	// 由引擎检查跳跃条件，返回角色当前是否能够跳跃。
	virtual bool CanJumpInternal_Implementation() const override;

private:
	// 每个角色只有一个扩展组件，负责协调各组件的初始化。
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Lyra|Character", Meta=(AllowPrivateAccess="true"))
	TObjectPtr<ULyraPawnExtensionComponent> PawnExtComponent;

	// 所有子蓝图共享这套相机结构，每个实例都有自己的相机。
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Lyra|Character", Meta=(AllowPrivateAccess="true"))
	TObjectPtr<ULyraCameraComponent> CameraComponent;
};
