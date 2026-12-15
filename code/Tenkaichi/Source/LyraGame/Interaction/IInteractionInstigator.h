// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致重复定义
#pragma once

// 引入引擎基础类型全家桶
#include "CoreMinimal.h"
// 引入技能基类；源项目原文如此（本文件实际只用 FInteractionQuery 与 FInteractionOption）
#include "Abilities/GameplayAbility.h"
// 引入交互选项结构体；FInteractionOption 的完整定义与 IInteractableTarget 前置声明都在这里
#include "InteractionOption.h"
// UHT 生成的反射代码；★ 必须是最后一个 include，名字必须与 .h 同名
#include "IInteractionInstigator.generated.h"

// 前置声明交互查询结构体；第 30 行形参 const FInteractionQuery& 只用引用，前置声明够
// ★ 用 struct 不用 class —— FInteractionQuery 是 USTRUCT
struct FInteractionQuery;

/**  */
// 声明 UINTERFACE；★ 与 19 号完全相同的两个说明符
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UInteractionInstigator : public UInterface
{
	// ★ 与 19 号一样用 GENERATED_BODY()，不是 15 号的 GENERATED_UINTERFACE_BODY
	GENERATED_BODY()
};

/**
 * 实现这个接口可以给交互流程加一个「仲裁者」。
 * 例如：有些游戏会给玩家弹一个菜单，让玩家自己选要执行哪种交互。
 * 这让你能从多个匹配结果里挑一条（前提是你的 ULyraGameplayAbility_Interact 子类
 * 生成了不止一条选项）。
 */
// 接口本体；★ 不继承任何东西
// ★ 只有一个方法 —— 与 19 号的两个方法形成对比
class IInteractionInstigator
{
	// ★ 与 19 号一样用 GENERATED_BODY()
	GENERATED_BODY()

public:
	/** 当存在不止一条选项需要裁决时会被调用。 */
	// 纯虚函数：派生类必须实现，从多条选项里挑出一条
	// ★ 返回值是 FInteractionOption（按值返回，不是引用 / 指针）
	// ★ 形参一 const FInteractionQuery& —— 查询参数（18 号结构体）
	// ★ 形参二 const TArray<FInteractionOption>& —— ★ const 引用，只读不写
	virtual FInteractionOption ChooseBestInteractionOption(const FInteractionQuery& InteractQuery, const TArray<FInteractionOption>& InteractOptions) = 0;
};