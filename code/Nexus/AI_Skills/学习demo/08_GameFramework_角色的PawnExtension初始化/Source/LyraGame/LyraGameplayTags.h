// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "NativeGameplayTags.h"

// 手写版已有。游戏实例和角色扩展组件共用同一组原生标签。
namespace LyraGameplayTags
{
    // 组件已经创建，可以接受扩展。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_Spawned);

    // 当前功能所需的数据已经齐备。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataAvailable);

    // 组件已经完成数据初始化。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataInitialized);

    // 可以参与游戏。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_GameplayReady);
}
