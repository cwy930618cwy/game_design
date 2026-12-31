# Source/Myra/LyraGameplayTags.cpp

<!-- S01-STEP-CODE -->

[第 15 课](#s15)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s15"></a>

## 第 15 课 · 用标签找到输入动作

[回到本课](../../课堂记录/S01_从空白到角色移动/15_用标签找到输入动作.md) · [总入口](../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#include "LyraGameplayTags.h"

// 模块加载时注册，蓝图选择器显示右侧带点的标签名。
namespace LyraGameplayTags
{
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Move, "InputTag.Move", "移动");
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Look_Mouse, "InputTag.Look.Mouse", "鼠标视角");
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_Spawned, "InitState.Spawned", "组件出现");
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataAvailable, "InitState.DataAvailable", "数据可读");
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataInitialized, "InitState.DataInitialized", "完成初始化");
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_GameplayReady, "InitState.GameplayReady", "可以游戏");
}
~~~
