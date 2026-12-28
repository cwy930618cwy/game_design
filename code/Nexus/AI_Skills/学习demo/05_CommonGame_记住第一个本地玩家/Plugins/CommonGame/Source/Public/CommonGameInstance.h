// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Engine/GameInstance.h"
#include "CommonGameInstance.generated.h"

// Demo 05 只演示 Lyra 的 CommonGame 如何记住第一个本地玩家。
// 本地玩家指这台设备上参与游戏的人。双人分屏时，同一台设备上就有两个本地玩家。
// S01 的 ULyraGameInstance 已经继承了这个类。这里是同名文件的教学版，不能和原文件重复定义。
//
// 完整版 CommonGame 还提供：
// UCommonLocalPlayer         通知本地玩家的控制器、角色或玩家状态发生了变化。
// UCommonUIExtensions        用 PushContentToLayer_ForPlayer 打开界面，用 PopContentFromLayer 移除界面。
// UPrimaryGameLayout         保存每个玩家的界面层，例如菜单层。
// UCommonMessagingSubsystem  请求显示确认框或错误提示。

// UE 创建并传入的本地玩家对象。
class ULocalPlayer;

// 同一局的本地玩家共用这个游戏实例，由它保存主玩家。
UCLASS(MinimalAPI, Abstract, Config=Game)
class UCommonGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	// UE 创建游戏实例时传入初始化器，交给父类。构造函数无返回值。
	COMMONGAME_API UCommonGameInstance(const FObjectInitializer& ObjectInitializer);

	// UE 添加本地玩家时调用。NewPlayer 是新玩家，UserId 是对应的平台用户标识。
	// 返回玩家在本地玩家列表中的下标。INDEX_NONE 表示添加失败。
	COMMONGAME_API virtual int32 AddLocalPlayer(ULocalPlayer* NewPlayer, FPlatformUserId UserId) override;

	// UE 移除本地玩家时调用。ExistingPlayer 是要离开的玩家，返回是否成功移除。
	COMMONGAME_API virtual bool RemoveLocalPlayer(ULocalPlayer* ExistingPlayer) override;

private:
	// 指向第一个成功加入的本地玩家。弱引用不会阻止 UE 回收已离开的玩家对象。
	TWeakObjectPtr<ULocalPlayer> PrimaryPlayer;
};
