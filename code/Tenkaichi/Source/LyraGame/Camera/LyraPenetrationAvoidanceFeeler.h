// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入引擎基础类型；FRotator / float / int32 都由它带进
#include "CoreMinimal.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraPenetrationAvoidanceFeeler.generated.h"

/**
 * 定义一个「触须」（探测射线）的结构体，用于摄像机穿透避让。
 */
// 声明为 USTRUCT；★ 括号是空的 —— ★ 没有 BlueprintType（前 23 个 USTRUCT 里第一个不带 BlueprintType 的）
// ★ 只在 C++ 里用，不进蓝图
USTRUCT()
// 一根摄像机避让触须的参数
// ★ 全工程第一次「USTRUCT 里写构造函数」—— 前 23 个 USTRUCT 都是纯数据、零成员函数
struct FLyraPenetrationAvoidanceFeeler
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	/** 相对主射线的方向偏差（旋转量） */
	// EditAnywhere 可在编辑器改；★ Category=PenetrationAvoidanceFeeler（无空格）
	UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
	FRotator AdjustmentRot;

	/** 这根触须撞到世界（墙/地面）时，对最终位置的影响权重 */
	UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
	float WorldWeight;

	/** 这根触须撞到 Pawn 时，对最终位置的影响权重（设为 0 就完全不和 Pawn 做碰撞检测） */
	UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
	float PawnWeight;

	/** 这条触须做碰撞探测时使用的半径大小（Sweep 的球半径） */
	UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
	float Extent;

	/** 上一次没撞到任何东西时，这根触须两次探测之间至少要隔多少帧 */
	UPROPERTY(EditAnywhere, Category=PenetrationAvoidanceFeeler)
	int32 TraceInterval;

	/** 距离下一次探测还有多少帧（运行时状态） */
	// ★ UPROPERTY(transient) —— transient 是小写 t（源项目原文，不是 Transient）；
	//   transient 表示「不参与序列化 / 存档」，是运行时临时值
	UPROPERTY(transient)
	int32 FramesUntilNextTrace;


	// 默认构造函数：把六个字段全部初始化成「中性值」
	// ★ 全工程第一次「USTRUCT 里写构造函数」
	// ★ 六项都写在成员初始化列表里，逗号在**行首**（与 19 号同款风格）
	FLyraPenetrationAvoidanceFeeler()
		: AdjustmentRot(ForceInit)
		, WorldWeight(0)
		, PawnWeight(0)
		, Extent(0)
		, TraceInterval(0)
		, FramesUntilNextTrace(0)
	{
	}

	// 带参构造函数：六个参数的版本（后两个有默认值 0）
	// ★ 第 53~57 行的续行缩进是**九个 Tab**（源项目原文，别改成对齐括号的 4 个 Tab）
	FLyraPenetrationAvoidanceFeeler(const FRotator& InAdjustmentRot,
									const float& InWorldWeight, 
									const float& InPawnWeight, 
									const float& InExtent, 
									const int32& InTraceInterval = 0, 
									const int32& InFramesUntilNextTrace = 0)
		: AdjustmentRot(InAdjustmentRot)
		, WorldWeight(InWorldWeight)
		, PawnWeight(InPawnWeight)
		, Extent(InExtent)
		, TraceInterval(InTraceInterval)
		, FramesUntilNextTrace(InFramesUntilNextTrace)
	{
	}
};