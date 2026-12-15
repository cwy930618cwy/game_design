// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止重复定义
#pragma once

// 引入引擎基础类型
#include "CoreMinimal.h"
// 引入技能基类；UGameplayAbility 与 FGameplayAbilitySpecHandle 在这里（GameplayAbilities 模块）
#include "Abilities/GameplayAbility.h"
// UHT 生成的反射代码；★ 必须是最后一个 include
#include "InteractionOption.generated.h"

// 前置声明可交互目标接口；TScriptInterface 的模板参数只写接口本体（I 前缀）
class IInteractableTarget;
// 前置声明用户控件；TSoftClassPtr<UUserWidget> 只需类型名
class UUserWidget;

/**  */
// 声明为蓝图可见的结构体；★ 交互系统里最重的纯数据结构
USTRUCT(BlueprintType)
// 单个「交互选项」；描述一次交互所需的全部信息
struct FInteractionOption
{
	// UHT 生成的样板代码
	GENERATED_BODY()

public:
	/** 可交互的目标对象 */
	// 只给蓝图读写；★ TScriptInterface 同时持有 UObject 指针与接口指针
	UPROPERTY(BlueprintReadWrite)
	TScriptInterface<IInteractableTarget> InteractableTarget;

	/** 交互可能返回的主文本 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Text;

	/** 交互可能返回的副文本 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText SubText;

	// 交互方式（下面列出两条互斥路径）
	//--------------------------------------------------------------

	// 1）往角色（Avatar）身上放一个技能，玩家执行交互时激活它

	/** 玩家靠近可交互物时，授予角色的技能 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> InteractionAbilityToGrant;

	// — 或者 —

	// 2）让被交互的对象自己带技能系统和交互技能，改为激活它那个技能

	/** 目标身上的技能系统；需要时用于 TargetInteractionHandle 与发送事件 */
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UAbilitySystemComponent> TargetAbilitySystem = nullptr;

	/** 为该选项在对象上激活的技能规格 */
	UPROPERTY(BlueprintReadOnly)
	FGameplayAbilitySpecHandle TargetInteractionAbilityHandle;

	// 界面部分
	//--------------------------------------------------------------

	/** 这一类交互要显示的控件 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftClassPtr<UUserWidget> InteractionWidgetClass;

	//--------------------------------------------------------------

// 第二个 public: 段；下面三个是运算符重载
public:
	// 相等比较：逐个字段比对
	// ★ 第 65 行 Other.InteractionAbilityToGrant&& 的 && 前没有空格（源项目原文，照抄）
	FORCEINLINE bool operator==(const FInteractionOption& Other) const
	{
		return InteractableTarget == Other.InteractableTarget &&
			InteractionAbilityToGrant == Other.InteractionAbilityToGrant&&
			TargetAbilitySystem == Other.TargetAbilitySystem &&
			TargetInteractionAbilityHandle == Other.TargetInteractionAbilityHandle &&
			InteractionWidgetClass == Other.InteractionWidgetClass &&
			Text.IdenticalTo(Other.Text) &&
			SubText.IdenticalTo(Other.SubText);
	}

	// 不等比较：直接复用 operator== 再取反
	FORCEINLINE bool operator!=(const FInteractionOption& Other) const
	{
		return !operator==(Other);
	}

	// 小于比较：只比接口指针；供排序 / 去重使用
	FORCEINLINE bool operator<(const FInteractionOption& Other) const
	{
		return InteractableTarget.GetInterface() < Other.InteractableTarget.GetInterface();
	}
};