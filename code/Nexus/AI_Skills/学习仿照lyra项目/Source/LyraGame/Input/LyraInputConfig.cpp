// 版权归 Epic Games 所有，保留所有权利。

// 引入上次写的配置类 ULyraInputConfig 和每一行的类型 FLyraInputAction。
#include "LyraInputConfig.h"

// 引入增强输入系统的动作类型 UInputAction。
#include "InputAction.h"

// 输入组件绑定动作时调用。入参 InputTag 是要找的标签，无出参。
// 返回首个匹配行中的动作指针。找不到就返回 nullptr。
const UInputAction* ULyraInputConfig::FindNativeInputActionForTag(const FGameplayTag& InputTag) const
{
    // 逐行查看这份配置。Action 代表当前这一整行。
    for (const FLyraInputAction& Action : NativeInputActions)
    {
        // 第一格已选动作，并且第二格的标签和传进来的标签完全相同。
        if (Action.InputAction && Action.InputTag == InputTag)
        {
            // 取出第一格的动作，立即结束查找。
            return Action.InputAction;
        }
    }

    // 所有行都看完了，仍然没有找到可用的动作。
    return nullptr;
}
