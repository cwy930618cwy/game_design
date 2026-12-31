# Source/Myra/Input/LyraInputConfig.cpp

<!-- S01-STEP-CODE -->

[第 15 课](#s15)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s15"></a>

## 第 15 课 · 用标签找到输入动作

[回到本课](../../../课堂记录/S01_从空白到角色移动/15_用标签找到输入动作.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#include "LyraInputConfig.h"

// 按精确标签取第一个有效动作。可选的视角动作允许暂时缺省。
const UInputAction* ULyraInputConfig::FindNativeInputActionForTag(const FGameplayTag& Tag, bool bLogNotFound) const
{
    for (const FLyraInputAction& Row : NativeInputActions)
    {
        if (Row.InputAction && Row.InputTag == Tag) return Row.InputAction.Get();
    }
    if (bLogNotFound) UE_LOG(LogTemp, Warning, TEXT("Missing action for %s"), *Tag.ToString());
    return nullptr;
}
~~~
