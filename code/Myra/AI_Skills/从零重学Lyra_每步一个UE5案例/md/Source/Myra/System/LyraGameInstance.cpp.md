# Source/Myra/System/LyraGameInstance.cpp

<!-- S01-STEP-CODE -->

[第 17 课](#s17)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s17"></a>

## 第 17 课 · 角色数据与四个初始化状态

[回到本课](../../../课堂记录/S01_从空白到角色移动/17_角色数据与四个初始化状态.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#include "LyraGameInstance.h"
#include "Components/GameFrameworkComponentManager.h"
#include "LyraGameplayTags.h"

// 第二个参数为 false，把新阶段放在第三个参数指定的阶段之后。
void ULyraGameInstance::Init()
{
    Super::Init();
    using namespace LyraGameplayTags;
    if (auto* Manager = GetSubsystem<UGameFrameworkComponentManager>())
    {
        Manager->RegisterInitState(InitState_Spawned, false, FGameplayTag());
        Manager->RegisterInitState(InitState_DataAvailable, false, InitState_Spawned);
        Manager->RegisterInitState(InitState_DataInitialized, false, InitState_DataAvailable);
        Manager->RegisterInitState(InitState_GameplayReady, false, InitState_DataInitialized);
    }
}
~~~
