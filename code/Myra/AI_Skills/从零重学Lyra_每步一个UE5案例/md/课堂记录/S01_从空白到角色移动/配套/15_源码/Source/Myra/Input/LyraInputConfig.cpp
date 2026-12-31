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
