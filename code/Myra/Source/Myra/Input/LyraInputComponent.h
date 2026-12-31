#pragma once
#include "EnhancedInputComponent.h"
#include "LyraInputConfig.h"
#include "LyraInputComponent.generated.h"

// 让 Hero 用标签找到并绑定输入动作。
UCLASS()
class MYRA_API ULyraInputComponent : public UEnhancedInputComponent
{
    GENERATED_BODY()
public:
    // 调用者给出配置、用途、触发时机和回调。缺失动作时按需记录警告。
    template<class UserClass, typename FuncType>
    void BindNativeAction(const ULyraInputConfig* Config, const FGameplayTag& Tag,
        ETriggerEvent Event, UserClass* Object, FuncType Func, bool bLogIfNotFound)
    {
        if (const UInputAction* Action = Config->FindNativeInputActionForTag(Tag, bLogIfNotFound))
        {
            BindAction(Action, Event, Object, Func);
        }
    }
};
