// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型；FText、TObjectPtr 等都在这里
#include "CoreMinimal.h"
// 引入 GameplayTags 的标签容器；FGameplayTagContainer 在这里
#include "GameplayTagContainer.h"
// 引入原生 GameplayTag 宏；UE_DECLARE_GAMEPLAY_TAG_EXTERN 在这里
#include "NativeGameplayTags.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraAbilitySimpleFailureMessage.generated.h"

// 声明一个原生标签（技能简单失败消息的频道名）
// ★ 本文件只声明；实际定义在 LyraGameplayAbility.cpp 第 41 行
// ★ 注意没有 LYRAGAME_API 前缀（对比 10 号 LyraNotificationMessage.h 有）
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_SIMPLE_FAILURE_MESSAGE);

// 声明为蓝图可见的结构体；没有 Const，消息可写
USTRUCT(BlueprintType)
// 技能「简单失败」消息；技能放不出来时用它告诉玩家原因
struct FLyraAbilitySimpleFailureMessage
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	// 失败的是哪个玩家；定向投递，只给他弹提示
	// 默认 nullptr；★ 本字段用到 APlayerController 但文件里没有前置声明或 include，靠间接包含
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<APlayerController> PlayerController = nullptr;

	// 失败原因标签（可多个）；如 Ability.Fail.Cooldown + Ability.Fail.Silenced
	UPROPERTY(BlueprintReadWrite)
	FGameplayTagContainer FailureTags;

	// 直接给玩家看的文字；用 FText 而不是 FString，为了支持本地化
	UPROPERTY(BlueprintReadWrite)
	FText UserFacingReason;
};