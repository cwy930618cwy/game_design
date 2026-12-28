// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "LyraInputConfig.generated.h"

// 增强输入系统中的动作资产。
class UInputAction;

// 输入配置中的一行，将一个动作和一个输入标签配对。
USTRUCT(BlueprintType)
struct FLyraInputAction
{
	GENERATED_BODY()

	// 在配置资产中选取的输入动作，例如项目现有的 IA_Move。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<const UInputAction> InputAction = nullptr;

	// 描述此动作的用途，限制在 InputTag 分类。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta=(Categories="InputTag"))
	FGameplayTag InputTag;
};

// 只读输入配置，多个英雄可以复用同一份资产。
UCLASS(BlueprintType, Const)
class LYRAGAME_API ULyraInputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	// 传入输入标签，返回匹配的原生输入动作，没有对应项就返回空。
	UFUNCTION(BlueprintCallable, Category="Lyra|Pawn")
	const UInputAction* FindNativeInputActionForTag(const FGameplayTag& InputTag) const;

	// 由 InputData_Hero 配置，交给英雄组件绑定到相应的成员方法。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta=(TitleProperty="InputAction"))
	TArray<FLyraInputAction> NativeInputActions;
};
