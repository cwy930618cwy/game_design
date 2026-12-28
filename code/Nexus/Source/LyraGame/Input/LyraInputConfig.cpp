// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraInputConfig.h"
#include "InputAction.h"

// 按完整标签查找，鼠标与摇杆虽然同属 Look，也会匹配各自的动作。
const UInputAction* ULyraInputConfig::FindNativeInputActionForTag(const FGameplayTag& InputTag) const
{
	// Action 是当前检查的配置项。
	for (const FLyraInputAction& Action : NativeInputActions)
	{
		if (Action.InputAction && Action.InputTag == InputTag)
		{
			return Action.InputAction;
		}
	}
	return nullptr;
}
