// 版权声明：Epic Games 保留所有权利

// 只编译一次；防止同一编译单元重复 include 导致结构体重复定义
#pragma once

// 引入原生 GameplayTag 宏；UE_DECLARE_GAMEPLAY_TAG_EXTERN 在这里
#include "NativeGameplayTags.h"

// UHT 生成的反射代码；★ 必须是最后一个 include
#include "LyraNotificationMessage.generated.h"

// 前置声明 UObject；第 58 行 TObjectPtr<UObject> 用到
class UObject;

// 声明一个原生标签；★ 本文件只声明，定义在 .cpp 第 11 行
// ★ LYRAGAME_API 在宏前面，导出的是「全局标签变量」而非类或函数
// ★ 宏名 = TAG_ + 路径用下划线（Lyra.AddNotification.Message）
LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Lyra_AddNotification_Message);

// 前置声明玩家状态；第 43 行 TObjectPtr<APlayerState> 用到
// ★ 注意它排在标签宏之后（源项目原文顺序如此）
class APlayerState;

// 一条投递给临时日志的消息（如击杀播报、拾取流）
// ★ 源项目原文注释（保留）
// A message destined for a transient log (e.g., an elimination feed or inventory pickup stream)
// 声明为蓝图可见的结构体；同样没有 Const，消息可写
USTRUCT(BlueprintType)
// ★ 整个结构体都导出（对比 09 号只导出 ToString 函数）—— 本结构体没有成员函数
struct LYRAGAME_API FLyraNotificationMessage
{
	// UHT 生成的样板代码
	GENERATED_BODY()

	// 目标频道；如 UI.Channel.EliminationFeed / UI.Channel.Pickup
	// 源项目原文注释：The destination channel
	UPROPERTY(BlueprintReadWrite, Category=Notification)
	FGameplayTag TargetChannel;

	// 目标玩家；留空表示所有本地玩家都能看到
	// 源项目原文注释：The target player (if none is set then it will display for all local players)
	UPROPERTY(BlueprintReadWrite, Category=Notification)
	TObjectPtr<APlayerState> TargetPlayer = nullptr;

	// 要显示的文字；用 FText 而不是 FString，为了支持本地化
	// 源项目原文注释：The message to display
	UPROPERTY(BlueprintReadWrite, Category=Notification)
	FText PayloadMessage;

	// 附带的标签；如样式 UI.Style.Warning
	// 源项目原文注释：Extra payload specific to the target channel (e.g., a style or definition asset)
	UPROPERTY(BlueprintReadWrite, Category=Notification)
	FGameplayTag PayloadTag;

	// 附带的资源对象；如一个图标资产或定义资产
	// 源项目原文注释（与上一字段完全相同，源项目就重复写了两遍）：Extra payload specific to the target channel (e.g., a style or definition asset)
	UPROPERTY(BlueprintReadWrite, Category=Notification)
	TObjectPtr<UObject> PayloadObject = nullptr;
};