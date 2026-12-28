// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "EnhancedInputComponent.h"
#include "Input/LyraInputConfig.h"
#include "LyraInputComponent.generated.h"

// 引擎根据 DefaultInput.ini 为玩家创建此组件，用标签绑定增强输入动作。
UCLASS(Config=Input)
class LYRAGAME_API ULyraInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	// 从 InputConfig 查 InputTag，在 TriggerEvent 触发时调用 Object 的 Func。
	template<class UserClass, typename FuncType>
	void BindNativeAction(const ULyraInputConfig* InputConfig, const FGameplayTag& InputTag,
		ETriggerEvent TriggerEvent, UserClass* Object, FuncType Func)
	{
		// IA 是输入配置返回的动作，未配置的动作无需绑定。
		if (const UInputAction* IA = InputConfig->FindNativeInputActionForTag(InputTag))
		{
			BindAction(IA, TriggerEvent, Object, Func);
		}
	}
};
