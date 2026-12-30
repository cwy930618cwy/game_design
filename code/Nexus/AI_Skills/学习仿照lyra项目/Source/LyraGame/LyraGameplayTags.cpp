// 版权归 Epic Games 所有，保留所有权利。

// 引入上一课写的七个变量声明。
#include "LyraGameplayTags.h"

// 和头文件使用同一个命名空间，让下面的定义对应到上一课的声明。
namespace LyraGameplayTags
{
    // 对应头文件第 13 行。组件已创建，可以接收扩展。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_Spawned, "InitState.Spawned", "组件已创建，可以接收扩展");

    // 对应头文件第 16 行。初始化需要的数据已经齐备。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataAvailable, "InitState.DataAvailable", "组件初始化所需的数据已齐备");

    // 对应头文件第 19 行。组件已经用这些数据完成初始化。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataInitialized, "InitState.DataInitialized", "组件已使用数据完成初始化");

    // 对应头文件第 22 行。组件可以参与游戏。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_GameplayReady, "InitState.GameplayReady", "可以开始游戏");

    // 对应头文件第 25 行。英雄组件用这个标签查找移动动作。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Move, "InputTag.Move", "平面移动");

    // 对应头文件第 28 行。用鼠标控制视角。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look_Mouse, "InputTag.Look.Mouse", "鼠标控制视角");

    // 对应头文件第 31 行。用手柄摇杆控制视角。
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look_Stick, "InputTag.Look.Stick", "手柄摇杆控制视角");
}
