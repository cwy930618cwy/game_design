// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎的队伍接口；UGenericTeamAgentInterface / IGenericTeamAgentInterface / FGenericTeamId 都在这里
// ★ 来自 AIModule 模块（引擎自带），Build.cs 的标准依赖已包含
#include "GenericTeamAgentInterface.h"
// 引入 UObject 定义；UObject 在委托参数里用到
#include "UObject/Object.h"

// 引入弱对象指针；本文件其实没直接用 TWeakObjectPtr，源项目原文保留
#include "UObject/WeakObjectPtr.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "LyraTeamAgentInterface.generated.h"

// 前置声明 TScriptInterface 模板；★ 全工程第一次「模板前置声明」
// ★ 为什么能这样写：第 62 行只把 TScriptInterface<ILyraTeamAgentInterface> 当类型名用
// ★ 与 19/20 号不同：那两份是直接 include 带进完整定义的
template <typename InterfaceType> class TScriptInterface;

// 声明一个动态多播委托（三个参数）；★ 全工程第一次用 DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams
// ★ 宏参数：委托类型名 / 参数1类型 / 参数1名 / 参数2类型 / 参数2名 / 参数3类型 / 参数3名
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnLyraTeamIndexChangedDelegate, UObject*, ObjectChangingTeam, int32, OldTeamID, int32, NewTeamID);

// 内联自由函数：把 FGenericTeamId 转成 int32
// ★ 全工程第一次写「文件级 inline 函数」（不是类成员、也不是 static）
inline int32 GenericTeamIdToInteger(FGenericTeamId ID)
{
	// NoTeam 时返回 INDEX_NONE（-1），否则隐式转 uint8 再转 int32
	return (ID == FGenericTeamId::NoTeam) ? INDEX_NONE : (int32)ID;
}

// 内联自由函数：把 int32 转回 FGenericTeamId
inline FGenericTeamId IntegerToGenericTeamId(int32 ID)
{
	// INDEX_NONE 时返回 NoTeam，否则构造 FGenericTeamId（参数是 uint8）
	return (ID == INDEX_NONE) ? FGenericTeamId::NoTeam : FGenericTeamId((uint8)ID);
}

/** 可被关联到队伍的 Actor 的接口 */
// 声明 UINTERFACE；★ 只有 meta 一个说明符，★ meta 的等号两边**没有空格**
// ★ 对比 19/20 号：那两个是 MinimalAPI + `meta = (...)` 带空格
UINTERFACE(meta=(CannotImplementInterfaceInBlueprint))
// U 类：★ 继承引擎的 UGenericTeamAgentInterface；★ 没有 LYRAGAME_API
class ULyraTeamAgentInterface : public UGenericTeamAgentInterface
{
	// ★ 老写法宏（与 15 号一致，不是 19/20 号的 GENERATED_BODY）
	GENERATED_UINTERFACE_BODY()
};

// I 类：★ 带 LYRAGAME_API；★ 继承引擎的 IGenericTeamAgentInterface
class LYRAGAME_API ILyraTeamAgentInterface : public IGenericTeamAgentInterface
{
	// ★ 老写法宏（与 15 号一致）
	GENERATED_IINTERFACE_BODY()

	// 取「队伍变更委托」的指针；派生类重写它返回自己那份委托；默认 nullptr
	virtual FOnLyraTeamIndexChangedDelegate* GetOnTeamIndexChangedDelegate() { return nullptr; }

	// 静态函数：新旧队伍不同才广播变更事件；实现在 .cpp 第 21~37 行
	static void ConditionalBroadcastTeamChanged(TScriptInterface<ILyraTeamAgentInterface> This, FGenericTeamId OldTeamID, FGenericTeamId NewTeamID);
	// ★ 【注意】下一行只有一个 Tab（源项目原文的脏行，不是纯空行）
	
	// 取队伍变更委托并断言非空；开发期拿不到就直接崩溃
	FOnLyraTeamIndexChangedDelegate& GetTeamChangedDelegateChecked()
	{
		// 调虚函数拿到派生类那份委托的指针
		FOnLyraTeamIndexChangedDelegate* Result = GetOnTeamIndexChangedDelegate();
		// check 断言：Result 为空直接崩溃，不带回退
		check(Result);
		// 解引用返回引用
		return *Result;
	}
};