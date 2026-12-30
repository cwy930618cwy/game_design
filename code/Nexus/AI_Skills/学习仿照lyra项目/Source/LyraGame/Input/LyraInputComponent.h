// 版权归 Epic Games 所有，保留所有权利。

// 避免重复包含这个头文件。
#pragma once

// 引入增强输入组件父类，它提供下面要用的 BindAction。
#include "EnhancedInputComponent.h"

// 引入第 27 课的输入配置类，让我们能调用第 28 课写的查找方法。
#include "Input/LyraInputConfig.h"

// UE 生成的头文件，放在所有 #include 的最后。
#include "LyraInputComponent.generated.h"

// 玩家使用的输入组件。根据标签查找动作，再把动作绑定到指定对象的方法上。
UCLASS(Config=Input)
class LYRAGAME_API ULyraInputComponent : public UEnhancedInputComponent
{
    // 接入 UE 为这个类生成的代码。
    GENERATED_BODY()

public:
    // 英雄组件初始化输入时调用。无出参，void 表示不返回值。
    // UserClass 是接收者的类型，FuncType 是成员函数指针的类型。
    template<class UserClass, typename FuncType>
    void BindNativeAction(
        // 从哪份配置里查动作。移动例子里用 InputData_Hero。
        const ULyraInputConfig* InputConfig,
        // 要找的标签。移动时传 InputTag.Move。
        const FGameplayTag& InputTag,
        // 动作处于什么事件时调用。移动时传 Triggered。
        ETriggerEvent TriggerEvent,
        // 让哪个对象响应。移动时传当前英雄组件。
        UserClass* Object,
        // 让这个对象执行哪个方法。移动时传 Input_Move 的成员函数指针。
        FuncType Func)
    {
        // 调用上次写的方法。IA 接住返回的动作指针，找到动作才进入大括号。
        if (const UInputAction* IA = InputConfig->FindNativeInputActionForTag(InputTag))
        {
            // 让父类保存这条绑定，等动作触发时再调用对应方法。
            BindAction(IA, TriggerEvent, Object, Func);
        }
    }
};