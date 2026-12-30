# 第 29 课 · 怎么把 IA_Move 绑定到 Input_Move？

[上一课 · 按标签找动作](28_怎么用InputTag.Move找到IA_Move_LyraInputConfig.cpp.md) · [谁调用了查找方法？](../答疑/28_谁在什么时候调用FindNativeInputActionForTag.md) · [学习目录](../../../00_学习目录.md)

上次你写到 [`return Action.InputAction;`](../../../../学习仿照lyra项目/Source/LyraGame/Input/LyraInputConfig.cpp#L20)。查移动标签时，这里返回的是 `IA_Move`。**今天写接住返回值的那段代码，告诉 UE 动作触发时要调用哪个方法。**

    上次写的 LyraInputConfig       用 InputTag.Move 找到 IA_Move
                                                 ↓
    今天写的 LyraInputComponent    把 IA_Move 的 Triggered 事件绑到 Input_Move
                                                 ↓
    以后写的 LyraHeroComponent     动作触发时，在 Input_Move 里处理移动

## 1. 只新建一个头文件

在 Rider 里右键手写项目的 [Source/LyraGame/Input](../../../../学习仿照lyra项目/Source/LyraGame/Input/) → 新建文件 → 输入 `LyraInputComponent.h`。留意文件名最后的 `Component`。

    Input/
    ├── LyraInputConfig.h       第 27 课，定义配置
    ├── LyraInputConfig.cpp     第 28 课，查找动作
    └── LyraInputComponent.h    第 29 课，绑定动作  ← 写这里

下面是这个新文件的全部内容。`BindNativeAction` 是模板方法，调用它的代码需要看到方法体，所以这次直接写在头文件里。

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

**手写到这里就停。** 下面的例子只用来对照参数。手写项目还没有英雄组件，今天不用写调用处。

## 2. 用移动这一个例子，把五个参数对上

打开 [S01 的 LyraHeroComponent.cpp 第 165～166 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L165)。这段代码写在英雄组件的成员方法里，所以 `this` 指向当前英雄组件。

    // 从角色数据里取出已经选好的输入配置。
    const ULyraInputConfig* InputConfig = PawnData->InputConfig;

    // LyraIC 是玩家的输入组件。英雄组件让它登记下面这条移动绑定。
    LyraIC->BindNativeAction(
        InputConfig,                      // ① InputConfig
        LyraGameplayTags::InputTag_Move,  // ② InputTag
        ETriggerEvent::Triggered,         // ③ TriggerEvent
        this,                             // ④ Object
        &ThisClass::Input_Move);          // ⑤ Func

**为什么传进来五个参数，最后 `BindAction` 只收四个？** 前两个参数一起查出了一个动作。剩下三个直接交给 UE。

    ① InputConfig  ─┐
                     ├─ 查找动作 → IA_Move       ──→ IA
    ② InputTag     ─┘
    ③ TriggerEvent ────────────── Triggered     ──→ TriggerEvent
    ④ Object       ────────────── 当前英雄组件   ──→ Object
    ⑤ Func         ────────────── Input_Move    ──→ Func

    最后执行    BindAction(IA, TriggerEvent, Object, Func);

把最后这行读成一句话就行。**当 `IA_Move` 触发时，让当前英雄组件执行 `Input_Move`。**

## 3. 为什么写 `&ThisClass::Input_Move`，后面没有括号？

登记绑定时，玩家还没按 W，也没有这次移动的方向值。`&ThisClass::Input_Move` 把“以后该调哪个方法”交给 UE。等玩家按 W、`IA_Move` 触发，UE 才带着当时的输入值调用 [Input_Move](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L374)。

    初始化时    查找动作 → 保存绑定
    按下 W 后   IA_Move 触发 → UE 传入方向值 → Input_Move 处理移动

这也解释了 `template` 那一行。编译器通过 `this` 推出 `UserClass` 是 `ULyraHeroComponent`，通过 `&ThisClass::Input_Move` 推出 `FuncType`。调用时不用手动填这两个类型。

<details>
<summary>原版 Lyra 和 UE 5.6 在哪里写了这些代码？</summary>

- [原版 LyraInputComponent.h 第 32～33 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L32) 声明模板，[第 42～50 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L42) 在同一头文件中实现。原版还有第六个参数 `bLogIfNotFound`，用来控制查找失败时是否打印日志。
- [原版 LyraHeroComponent.cpp 第 274～285 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L274) 先从玩家输入组件取得 `LyraIC`，再调用 `BindNativeAction`。移动这次传给日志开关的是 `false`。本课沿用 [S01 的五参数版本](../../../../../Source/LyraGame/Input/LyraInputComponent.h#L17)，对应你上一课的单参数查找方法。调用前由英雄组件[确认输入配置存在](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L141)。
- [UE 5.6 的 EnhancedInputComponent.h 第 448～457 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h#L448) 保存动作与方法的绑定。[第 325～327 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h#L325) 在执行回调时把动作值传给接收者。
- [原版 DefaultInput.ini 第 33 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Config/DefaultInput.ini#L33) 指定默认输入组件。今天写完头文件，只完成了组件的定义。让手写项目实际用上它还需要这项配置以及英雄组件的调用。

</details>

[下一课 · UE 怎么知道要创建 LyraInputComponent？](30_UE怎么知道要创建LyraInputComponent_DefaultInput.ini.md)
