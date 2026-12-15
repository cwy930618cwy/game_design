// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型全家桶；TWeakObjectPtr 就在这里
#include "CoreMinimal.h"
// 引入技能基类头文件；源项目原文如此（本文件三个字段一个都不用技能类型）
// ★ 属于「多 include 但无害」，铁律要求照抄不删
#include "Abilities/GameplayAbility.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "InteractionQuery.generated.h"


/**  */
// 声明为蓝图可见的结构体；★ 交互 UI 是蓝图写的，要能构造查询
// ★ 没有 Const —— 查询参数是可写数据
USTRUCT(BlueprintType)
// 交互查询参数；告诉可交互物「是谁在问」以及「附带什么额外信息」
// ★ 三个字段清一色 TWeakObjectPtr —— 不延长任何对象生命周期
struct FInteractionQuery
{
	// UHT 生成的样板代码；★ 必须是结构体里第一件事
	GENERATED_BODY()

public:
	/** 发起请求的 Pawn。 */
	// 只有 BlueprintReadWrite，没有 EditAnywhere —— 运行时由 C++ 填
	// ★ TWeakObjectPtr 不是 TObjectPtr：弱引用不阻止 GC 回收
	// ★ 为什么用弱引用：查询是「一帧内用完即弃」的临时参数，
	//    持有强引用会平白延长 Avatar 的生命周期，造成内存泄漏式悬挂
	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<AActor> RequestingAvatar;

	/** 允许单独指定一个控制器 —— 它不必与发起 Avatar 的拥有者相同。 */
	// 说明符与上面逐字相同
	// ★ 为什么能与 Avatar 的 Owner 不同：比如观战 / 远程操控（用 A 的视角操作 B）
	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<AController> RequestingController;

	/** 一个通用 UObject 插槽，用来塞入交互所需的额外数据 */
	// ★ 类型是 UObject 而不是具体子类：泛型插槽，各交互自己 Cast
	// ★ 典型用法：塞一个 ULyraInteractionContext / 一张配置表 / 一个 Payload 结构
	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<UObject> OptionalObjectData;
};