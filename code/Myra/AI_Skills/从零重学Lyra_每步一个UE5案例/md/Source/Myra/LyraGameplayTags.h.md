# Source/Myra/LyraGameplayTags.h

<!-- S01-STEP-CODE -->

[第 15 课](#s15)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s15"></a>

## 第 15 课 · 用标签找到输入动作

[回到本课](../../课堂记录/S01_从空白到角色移动/15_用标签找到输入动作.md) · [总入口](../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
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
~~~
