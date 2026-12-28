// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraCameraComponent.h"
#include "GameFramework/Actor.h"

// 蓝图或其他组件只需要提供 Actor，无需知道角色蓝图的具体类型。
ULyraCameraComponent* ULyraCameraComponent::FindCameraComponent(const AActor* Actor)
{
	return Actor ? Actor->FindComponentByClass<ULyraCameraComponent>() : nullptr;
}
