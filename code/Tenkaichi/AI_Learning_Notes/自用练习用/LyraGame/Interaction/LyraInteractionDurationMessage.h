// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型；TObjectPtr 由它带进
#include "CoreMinimal.h"
// 引入 GameplayTags 的标签容器；本文件其实不用 FGameplayTagContainer，源项目原文保留
#include "GameplayTagContainer.h"
// 引入原生 GameplayTag 宏；UE_DECLARE_GAMEPLAY_TAG_EXTERN 在这里
#include "NativeGameplayTags.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraInteractionDurationMessage.generated.h"

// 声明一个原生标签（长按交互进度消息的频道名）
// ★ 本文件只声明；实际定义在 Interaction/Abilities/LyraGameplayAbility_Interact.cpp 第 19 行
// ★ 没有 LYRAGAME_API 前缀（与 14 号一致，与 10 号相反）
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_INTERACTION_DURATION_MESSAGE);

// 声明为蓝图可见的结构体；没有 Const，消息可写
USTRUCT(BlueprintType)
// 长按交互的进度消息；告诉 UI「现在按了多久」
struct FLyraInteractionDurationMessage
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	// 谁在按；★ 是 AActor 不是 APlayerController（对比 14 号）
	// ★ 本文件没有任何 AActor 的前置声明或 include，靠 CoreMinimal 间接包含
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<AActor> Instigator = nullptr;
	
	// 需要按多久（秒）；★ float 不是 double（与 09 号 Magnitude 相反）
	// ★ 默认值是 0 不是 0.0f —— 源项目原文
	UPROPERTY(BlueprintReadWrite)
	float Duration = 0;
};