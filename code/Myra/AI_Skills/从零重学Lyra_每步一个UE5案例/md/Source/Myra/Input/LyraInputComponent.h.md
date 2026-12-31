# Source/Myra/Input/LyraInputComponent.h

<!-- S01-STEP-CODE -->

[第 18 课](#s18)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s18"></a>

## 第 18 课 · 让Hero接通W键

[回到本课](../../../课堂记录/S01_从空白到角色移动/18_让Hero接通W键.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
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
~~~
