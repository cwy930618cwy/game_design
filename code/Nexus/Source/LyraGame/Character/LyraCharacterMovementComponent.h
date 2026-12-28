// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "GameFramework/CharacterMovementComponent.h"
#include "LyraCharacterMovementComponent.generated.h"

// 取代引擎角色默认的移动组件，仍使用引擎的行走、重力和碰撞模拟。
UCLASS(MinimalAPI, Config=Game)
class ULyraCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	// 引擎检查跳跃条件时调用，返回当前移动状态是否允许尝试跳跃。
	LYRAGAME_API virtual bool CanAttemptJump() const override;
};
