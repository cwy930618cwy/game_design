// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入可流式加载管理器；FStreamableHandle / TSharedPtr 相关都在这里
#include "Engine/StreamableManager.h"

// 声明一个「单参数委托」类型（非动态、非多播）；参数是一个 float（新进度）
// ★ 全工程第一次用 DECLARE_DELEGATE_OneParam（普通委托宏，不是 DYNAMIC 版）
// ★ 参数名写在块注释里：/*新进度*/ （源项目原文是 /*NewProgress*/，已译中文）
DECLARE_DELEGATE_OneParam(FLyraAssetManagerStartupJobSubstepProgress, float /*新进度*/);

/** 负责从可流式句柄上报进度 */
// ★ 普通结构体（★ 不是 USTRUCT、没有 GENERATED_BODY、没有 U 前缀）
struct FLyraAssetManagerStartupJob
{
	// 子步骤进度委托；由外部赋值，内部用它回调上报进度
	FLyraAssetManagerStartupJobSubstepProgress SubstepProgressDelegate;
	// 任务本体；形参是「本任务的 const 引用 + 一个可写的 FStreamableHandle 智能指针引用」
	// ★ 全工程第一次用 TFunction（std::function 的 UE 版）
	TFunction<void(const FLyraAssetManagerStartupJob&, TSharedPtr<FStreamableHandle>&)> JobFunc;
	// 任务名（日志里打印用）
	FString JobName;
	// 权重（占整个启动加载总进度的比例）
	float JobWeight;
	// 上次更新进度的时间（秒）；★ mutable —— 允许在 const 成员函数里改它
	// ★ 全工程第一次用 mutable
	mutable double LastUpdate = 0;

	/** 简单任务：全同步 */
	// 构造函数：形参依次是 任务名 / 任务函数 / 权重
	// ★ 三个形参在同一行；★ 初始化列表逗号在**行首**（同 19 号风格）
	// ★ 注意 SubstepProgressDelegate 与 LastUpdate 不在初始化列表里（默认构造即 0 / 空委托）
	FLyraAssetManagerStartupJob(const FString& InJobName, const TFunction<void(const FLyraAssetManagerStartupJob&, TSharedPtr<FStreamableHandle>&)>& InJobFunc, float InJobWeight)
		: JobFunc(InJobFunc)
		, JobName(InJobName)
		, JobWeight(InJobWeight)
	{}

	/** 执行实际加载；如果创建了句柄就把它返回 */
	// 执行任务本体；返回它创建的句柄（可能为空）；★ 末尾 const
	TSharedPtr<FStreamableHandle> DoJob() const;

	// 上报子步骤进度（外部直接调）；★ const
	void UpdateSubstepProgress(float NewProgress) const
	{
		// ExecuteIfBound：委托已绑定时才执行（不绑定就静默跳过）
		SubstepProgressDelegate.ExecuteIfBound(NewProgress);
	}

	// 从可流式句柄读进度并上报；★ const，形参是 TSharedRef（非空引用）
	// ★ 注意：TSharedRef 与 TSharedPtr 不同 —— TSharedRef 不能为空
	void UpdateSubstepProgressFromStreamable(TSharedRef<FStreamableHandle> StreamableHandle) const
	{
		// 只有绑定了委托才去读进度
		if (SubstepProgressDelegate.IsBound())
		{
			// 取句柄进度会遍历很大的图，开销相当大（所以要限频）
			// ★ 源项目原文注释里的 traverses() 写法照译
			double Now = FPlatformTime::Seconds();
			// 限频：距上次更新超过 1/60 秒才更新（★ 源项目原文是 LastUpdate - Now）
			if (LastUpdate - Now > 1.0 / 60)
			{
				// 取进度（0~1）并直接回调
				SubstepProgressDelegate.Execute(StreamableHandle->GetProgress());
				// 记录本次更新时间
				LastUpdate = Now;
			}
		}
	}
};