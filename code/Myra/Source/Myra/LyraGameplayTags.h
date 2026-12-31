#pragma once
#include "NativeGameplayTags.h"

namespace LyraGameplayTags
{
    // 移动
    MYRA_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);
    // 鼠标视角
    MYRA_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look_Mouse);
    // 组件出现
    MYRA_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_Spawned);
    // 数据可读
    MYRA_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataAvailable);
    // 完成初始化
    MYRA_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataInitialized);
    // 可以游戏
    MYRA_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_GameplayReady);
}
