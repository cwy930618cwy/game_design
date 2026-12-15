// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型全家桶
#include "CoreMinimal.h"
// 引入技能基类；本文件第 50 行用到 FGameplayTag 与 FGameplayEventData
// ★ FGameplayEventData 的完整定义来自 GameplayAbilities 模块
#include "Abilities/GameplayAbility.h"
// 引入交互选项结构体；FInteractionOption 与 IInteractableTarget 的前置声明都在这里
// ★ 第 10 行的前置声明其实是冗余的（InteractionOption.h 已经写了 class IInteractableTarget;）
#include "InteractionOption.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "IInteractableTarget.generated.h"

// 前置声明交互查询结构体；第 47 行形参 const FInteractionQuery& 只用引用，前置声明够
// ★ 为什么不用 include InteractionQuery.h：
//   第 47 行是**函数声明**且形参是引用，编译器只需知道结构体名
//   真正传给派生类的实现时才需要完整定义
struct FInteractionQuery;

/**  */
// 交互选项构造辅助类；★ 不是接口、不是 USTRUCT、不带 U 前缀
// ★ 它是一个纯 C++ 类，只活在一次 GatherInteractionOptions 调用期间
class FInteractionOptionBuilder
{
public:
	// 构造函数：接管「谁在交互」+「往哪个数组塞选项」
	// ★ 第一个形参是 TScriptInterface<IInteractableTarget> —— 按值传
	// ★ 第二个形参是 TArray<FInteractionOption>& —— 引用，因为要往里塞
	// ★ 注意两个形参在同一行，没有换行
	FInteractionOptionBuilder(TScriptInterface<IInteractableTarget> InterfaceTargetScope, TArray<FInteractionOption>& InteractOptions)
		// 成员初始化列表第一项：★ 逗号写在**下一行行首**（源项目原文风格）
		: Scope(InterfaceTargetScope)
		// 第二项
		, Options(InteractOptions)
	{
	}

	// 往数组里塞一条选项，并自动把 InteractableTarget 填成本类的 Scope
	// ★ 这是本类存在的唯一理由：省掉每个可交互物自己写 SetObject + SetInterface
	void AddInteractionOption(const FInteractionOption& Option)
	{
		// Add_GetRef 塞进去并直接返回引用，省掉「先 Add 再 [Index]」
		FInteractionOption& OptionEntry = Options.Add_GetRef(Option);
		// 统一把「谁在交互」写进去，调用方不用管
		OptionEntry.InteractableTarget = Scope;
	}

private:
	// 交互发起者（同时含 UObject 指针 + 接口指针）
	TScriptInterface<IInteractableTarget> Scope;
	// 目标数组的引用；★ 必须是引用，否则塞进去的数据会丢
	TArray<FInteractionOption>& Options;
};

/**  */
// 声明 UINTERFACE；★ 两个说明符：MinimalAPI + meta=(CannotImplementInterfaceInBlueprint)
// ★ 注意用的是 GENERATED_BODY()，不是 15 号那个 GENERATED_UINTERFACE_BODY()
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UInteractableTarget : public UInterface
{
	// ★ U 类这里用 GENERATED_BODY()（15 号用的是 GENERATED_UINTERFACE_BODY）
	GENERATED_BODY()
};

/**  */
// 接口本体；★ 同样不继承任何东西
// ★ 与 15 号的区别：本类用 GENERATED_BODY()，15 号用 GENERATED_IINTERFACE_BODY()
class IInteractableTarget
{
	// ★ I 类这里也用 GENERATED_BODY()
	GENERATED_BODY()

public:
	/**  */
	// 纯虚函数：派生类必须实现，往 OptionBuilder 里塞自己能提供的交互选项
	// ★ = 0 纯虚，与 15 号两个方法一样
	// ★ 形参一 const FInteractionQuery& —— 查询参数（第 18 号结构体）
	// ★ 形参二 FInteractionOptionBuilder& —— 非 const 引用，要往里塞东西
	virtual void GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& OptionBuilder) = 0;

	/**  */
	// 虚函数，★ 有空的函数体 { } —— 派生类可选重写，不重写就用这个空实现
	// ★ 与上面那个 = 0 形成对比：一个是「必须」，一个是「可选」
	// ★ 形参 FGameplayEventData& InOutEventData —— 非 const 引用，函数会把结果写回去
	virtual void CustomizeInteractionEventData(const FGameplayTag& InteractionEventTag, FGameplayEventData& InOutEventData) { }
};