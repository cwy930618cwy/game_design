// 版权归 Epic Games 所有，保留所有权利。
#include "LyraGameplayTags.h"

// 手写版已有。每次定义依次指定 C++ 变量名、实际标签名和中文说明。
namespace LyraGameplayTags
{
    // 第一个阶段。组件已经存在。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_Spawned, "InitState.Spawned", "组件已创建，可以接收扩展");

    // 第二个阶段。本组件需要的数据已经齐备。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataAvailable, "InitState.DataAvailable", "组件初始化所需的数据已齐备");

    // 第三个阶段。数据初始化完成。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataInitialized, "InitState.DataInitialized", "组件已使用数据完成初始化");

    // 第四个阶段。可以开始游戏。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_GameplayReady, "InitState.GameplayReady", "可以开始游戏");
}
