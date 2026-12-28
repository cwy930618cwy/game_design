// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Camera/CameraComponent.h"
#include "LyraCameraComponent.generated.h"

// 角色的相机入口。基础阶段使用引擎相机取景，暂不引入模式混合。
UCLASS()
class LYRAGAME_API ULyraCameraComponent : public UCameraComponent
{
	GENERATED_BODY()

public:
	// 传入要查看的角色，返回它的相机组件。没有相机时返回空。
	UFUNCTION(BlueprintPure, Category="Lyra|Camera")
	static ULyraCameraComponent* FindCameraComponent(const AActor* Actor);

	// 返回相机正在观察的角色，默认就是挂载相机的对象。
	virtual AActor* GetTargetActor() const { return GetOwner(); }
};
