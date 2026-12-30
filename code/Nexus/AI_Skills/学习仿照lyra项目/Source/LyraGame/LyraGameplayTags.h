// 版权归 Epic Games 所有，保留所有权利。

// 同一次编译中，避免重复包含这个头文件。
#pragma once

// 引入 UE 声明原生标签所用的宏。第 03 课已经添加了 GameplayTags 依赖。
#include "NativeGameplayTags.h"

// 把项目共用的标签放在 LyraGameplayTags 命名空间里。
namespace LyraGameplayTags
{
    // 组件已创建，可以接收扩展。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_Spawned);

    // 初始化需要的数据已经齐备。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataAvailable);

    // 组件已经用这些数据完成初始化。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataInitialized);

    // 组件已准备好参与游戏。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_GameplayReady);

    // 平面移动。英雄组件用这个标签查找移动动作。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);

    // 使用鼠标控制视角。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look_Mouse);

    // 使用手柄摇杆控制视角。
    LYRAGAME_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look_Stick);
}