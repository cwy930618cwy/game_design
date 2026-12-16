// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型；TArray / TOptional / AActor 都靠它带进
#include "CoreMinimal.h"
// 引入接口基础设施；UInterface 与 GENERATED_BODY 的接口语义在这里
#include "UObject/Interface.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraCameraAssistInterface.generated.h"

/** */
// 声明 UINTERFACE；★ 只有一个说明符 BlueprintType（注意这里没有 MinimalAPI、没有 meta）
// ★ 注意第 14 行 `/** */` 中间只有**一个空格**（对比 18 号是两个空格）
UINTERFACE(BlueprintType)
// U 类（壳）；★ 继承 UInterface；★ 没有 LYRAGAME_API
class ULyraCameraAssistInterface : public UInterface
{
	// ★ 新写法宏（与 19/20 号一致，不是 15/22 号的老写法）
	GENERATED_BODY()
};

// I 类（本体）；★ 不继承任何东西；★ 没有 LYRAGAME_API；★ 没有前置声明
class ILyraCameraAssistInterface
{
	// ★ 新写法宏（与 19/20 号一致）
	GENERATED_BODY()

public:
	/**
	 * 取得「允许摄像机穿透」的 Actor 列表。在第三人称摄像机里很有用：
	 * 当你需要跟随摄像机忽略某些对象时（例如一批视角目标、Pawn、
	 * 载具等等）。
	 */
	// 虚函数，带空的函数体 `{ }` —— 派生类可选重写，不重写就不给任何可穿透对象
	// ★ 函数名里 Pentration 少了一个 e —— 源项目原文的拼写错误，照抄不改
	// ★ 形参是 TArray<const AActor*>& 非 const 引用，函数往里填；末尾 const
	virtual void GetIgnoredActorsForCameraPentration(TArray<const AActor*>& OutActorsAllowPenetration) const { }

	/**
	 * 要防止穿透的目标 Actor。通常几乎总是视角目标（ViewTarget）；
	 * 若不实现，这一默认行为保持不变。不过，有时视角目标并不是你想要保持在
	 * 画面里的那个根 Actor。
	 */
	// 返回 TOptional<AActor*>（可空的值类型）；默认返回空 TOptional，表示「用默认行为」
	// ★ 函数体写成**多行**（`{` 换行 `return ...;` 换行 `}`），不是 `{ }` 单行
	virtual TOptional<AActor*> GetCameraPreventPenetrationTarget() const
	{
		return TOptional<AActor*>();
	}

	/** 摄像机穿透焦点目标时调用。可用于在目标被重叠时把它隐藏起来。 */
	// 空实现 `{ }` —— 派生类可选重写，做「被穿透时隐藏自己」之类的表现
	// ★ 这个函数**没有 const**（对比前两个都有 const）
	virtual void OnCameraPenetratingTarget() { }
};