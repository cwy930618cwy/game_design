// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型；FString、double 等都在这里
#include "CoreMinimal.h"
// 引入 GameplayTags 的标签容器；FGameplayTag 与 FGameplayTagContainer 在这里
#include "GameplayTagContainer.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraVerbMessage.generated.h"

// 一条通用消息，格式为「发起者 动词 承受者」（带上下文标签与数值）
// ★ 源项目原文注释（保留）
// Represents a generic message of the form Instigator Verb Target (in Context, with Magnitude)
// 声明为蓝图可见的结构体；★ 注意没有 Const —— 消息是可写的流水数据，不是只读资产
USTRUCT(BlueprintType)
// 动词消息结构体；七个字段共同描述「谁 对 谁 做了什么」
struct FLyraVerbMessage
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 动词标签；如 Lyra.Verb.Kill / Lyra.Verb.Heal / Lyra.Verb.Pickup
	// 蓝图可读写，归到 Gameplay 分组
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTag Verb;

	// 发起者；用 UObject 而不是 AActor，这样能力实例 / 子系统也能当发起者
	// 默认 nullptr，表示未指定
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	TObjectPtr<UObject> Instigator = nullptr;

	// 承受者；同样是 UObject，最宽类型
	// 默认 nullptr
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	TObjectPtr<UObject> Target = nullptr;

	// 发起者身上的标签；如开火时身上有 Status.Burning → 附带燃烧
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTagContainer InstigatorTags;

	// 承受者身上的标签；如目标有 Status.Shielded → 伤害减免
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTagContainer TargetTags;

	// 事件本身的上下文标签；如 Context.Headshot / Context.Critical，与「谁」「对谁」无关
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	FGameplayTagContainer ContextTags;

	// 数值；伤害量 / 治疗量 / 拾取数量都填这里
	// ★ double 不是 float（UE5 LWC 之后的写法），默认 1.0 表示「发生了一次」
	UPROPERTY(BlueprintReadWrite, Category=Gameplay)
	double Magnitude = 1.0;

	// 返回本消息的可读调试串
	// ★ LYRAGAME_API 在返回类型前面（不是结构体名前面），实现在 LyraVerbMessageHelpers.cpp:16
	// Returns a debug string representation of this message
	LYRAGAME_API FString ToString() const;
};