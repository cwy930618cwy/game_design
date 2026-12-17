// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型
#include "CoreMinimal.h"
// 引入枚举范围辅助头；ENUM_RANGE_BY_COUNT 宏与 TRange 在这里
#include "Misc/EnumRange.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraPerformanceStatTypes.generated.h"

//////////////////////////////////////////////////////////////////////

// 这个性能数值要怎么显示
// 声明为蓝图可见枚举；★ 与 25 号的 UENUM() 空括号不同，这里带 BlueprintType
UENUM(BlueprintType)
// 强类型枚举，底层类型必须是 uint8 —— UHT 只支持 uint8
enum class ELyraStatDisplayMode : uint8
{
	// 不显示这项数值
	Hidden,

	// 以纯文本形式显示
	TextOnly,

	// 以图表形式显示
	GraphOnly,

	// 文本和图表同时显示
	TextAndGraph
};

//////////////////////////////////////////////////////////////////////

// 可以显示在屏幕上的各种性能统计项
// 声明为蓝图可见枚举
UENUM(BlueprintType)
// 第二个强类型枚举；★ 值多、★ 最后一个带 UMETA(Hidden)
enum class ELyraDisplayablePerformanceStat : uint8
{
	// stat fps（单位 Hz）
	ClientFPS,

	// 服务器 tick 频率（单位 Hz）
	ServerFPS,
	
	// 等待垂直同步或帧率限制时的空闲时间（单位秒）
	// ★ 【注意】上一行（ServerFPS 后）是一个 Tab 的空行（源项目原文）
	IdleTime,

	// Stat unit 总体耗时（单位秒）
	FrameTime,

	// Stat unit 游戏线程耗时（单位秒）
	FrameTime_GameThread,

	// Stat unit 渲染线程耗时（单位秒）
	FrameTime_RenderThread,

	// Stat unit RHI 线程耗时（单位秒）
	FrameTime_RHIThread,

	// Stat unit 推算的 GPU 耗时（单位秒）
	FrameTime_GPU,

	// 网络 ping（单位毫秒）
	Ping,

	// 收到的数据包丢失百分比（%）
	PacketLoss_Incoming,

	// 发出的数据包丢失百分比（%）
	PacketLoss_Outgoing,

	// 最近一秒收到的数据包数量
	PacketRate_Incoming,

	// 过去一秒发出的数据包数量
	PacketRate_Outgoing,

	// 收到的数据包平均大小（字节）
	PacketSize_Incoming,

	// 发出的数据包平均大小（字节）
	PacketSize_Outgoing,

	// 新增的统计项应写在这之前
	// ★ UMETA(Hidden) —— 在蓝图下拉列表里隐藏这个「计数哨兵」值
	Count UMETA(Hidden)
};

// 声明这个枚举的合法范围 = [0, Count)；供 TEnumRange<ELyraDisplayablePerformanceStat>() 遍历用
ENUM_RANGE_BY_COUNT(ELyraDisplayablePerformanceStat, ELyraDisplayablePerformanceStat::Count);

//////////////////////////////////////////////////////////////////////