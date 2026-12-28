// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraGameplayTags.h"

// 加载游戏模块时注册标签，字符串与 Lyra 数据资产使用的名称一致。
namespace LyraGameplayTags
{
	// 组件已创建，可以接收扩展。
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_Spawned, "InitState.Spawned", "组件已创建，可以接收扩展");
	// 组件初始化所需的数据已齐备。
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataAvailable, "InitState.DataAvailable", "组件初始化所需的数据已齐备");
	// 组件已使用数据完成初始化。
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataInitialized, "InitState.DataInitialized", "组件已使用数据完成初始化");
	// 可以开始游戏。
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_GameplayReady, "InitState.GameplayReady", "可以开始游戏");
	// 平面移动。
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Move, "InputTag.Move", "平面移动");
	// 鼠标控制视角。
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look_Mouse, "InputTag.Look.Mouse", "鼠标控制视角");
	// 手柄摇杆控制视角。
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look_Stick, "InputTag.Look.Stick", "手柄摇杆控制视角");
}
