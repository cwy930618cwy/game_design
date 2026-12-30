# 第 28 课答疑 · 谁在什么时候调用 FindNativeInputActionForTag？

**直接调用它的是 `ULyraInputComponent::BindNativeAction()`。** 打开原版 [LyraInputComponent.h 第 46 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L46)，看 `InputConfig->` 后面的方法名。

    // 传入标签和日志开关。找到动作时，IA 接住返回的动作指针。
    if (const UInputAction* IA = InputConfig->FindNativeInputActionForTag(InputTag, bLogIfNotFound))
    {
        // 用刚找到的动作绑定响应方法。移动这一项会把 IA_Move 绑到 Input_Move。
        BindAction(IA, TriggerEvent, Object, Func);
    }

你写的查找方法在**初始化玩家输入时**就被调用了。按下 W 时，移动动作触发已经绑好的 `Input_Move`。

## 1. 从谁开始？只看移动这一条

    英雄组件 LyraHeroComponent.cpp
    第 171 行  InitializePlayerInput(Pawn->InputComponent)
         │    开始给这个玩家设置输入
         ↓
    第 285 行  LyraIC->BindNativeAction(...)
         │    把移动标签 InputTag_Move 和移动方法 Input_Move 交给输入组件
         ↓
    输入组件 LyraInputComponent.h
    第  46 行  InputConfig->FindNativeInputActionForTag(...)
         │    拿着 InputTag.Move 去查配置
         ↓
    输入配置 LyraInputConfig.cpp
    第  20 行  return Action.InputAction;
         │    找到 IA_Move，返回给刚才第 46 行的 IA
         ↓
    输入组件 LyraInputComponent.h
    第  48 行  BindAction(IA, TriggerEvent, Object, Func)
              记住 IA_Move 触发时要调用英雄组件的 Input_Move

到这里，玩家还没按 W。等玩家按下 W，才走下面这段。

    W → IA_Move 触发 → Input_Move 读取方向 → AddMovementInput 请求向前移动

看原版 [Input_Move 第 374～399 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L374)。这里已经有方向值了，无需再按标签查一遍。

## 2. 第 46 行的值是谁传进来的？

点开 [LyraHeroComponent.cpp 第 285 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285)。原版把下面这次调用写在一行里，这里按参数拆开。

    // 英雄组件请输入组件绑定移动动作。这个方法返回 void，无出参。
    LyraIC->BindNativeAction(
        // InputConfig，角色选中的输入配置。射击英雄用的是 InputData_Hero。
        InputConfig,
        // InputTag，要查的标签，值为 InputTag.Move。
        LyraGameplayTags::InputTag_Move,
        // TriggerEvent，动作触发时调用下面的方法。
        ETriggerEvent::Triggered,
        // Object，接收回调的当前英雄组件。
        this,
        // Func，要调用的移动方法。这里交给输入组件保存，稍后触发时才执行。
        &ThisClass::Input_Move,
        // bLogIfNotFound，找不到动作时不打印错误。
        false);

回头看第 46 行，只用到这六项中的三项。`InputConfig` 决定**去哪份配置找**，`InputTag` 决定**找哪一行**，`bLogIfNotFound` 决定**没找到时要不要打日志**。其余三项留给第 48 行的 `BindAction`。

你在[手写版第 11 行](../../../../学习仿照lyra项目/Source/LyraGame/Input/LyraInputConfig.cpp#L11)只接收一个标签，和第 28 课一致。原版多传一个日志开关。对应的 [S01 输入组件第 22 行](../../../../../Source/LyraGame/Input/LyraInputComponent.h#L22) 调用的就是单参数版本。你目前的手写目录还没写到这个输入组件，所以在那里只能看到查找方法的声明和实现。

## 3. 为什么全局搜索只看到一处调用，实际却会查五次？

在本机原版 Lyra 的 `Source` 和 `Plugins` C++ 源码中搜索 `FindNativeInputActionForTag`，排除生成文件后有三处匹配。

| 打开原版文件 | 这一行在做什么 |
| --- | --- |
| [LyraInputConfig.h 第 48 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputConfig.h#L48) | 声明方法，告诉调用者可以传什么 |
| [LyraInputConfig.cpp 第 14 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputConfig.cpp#L14) | 定义方法，写明查找过程 |
| [LyraInputComponent.h 第 46 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L46) | **直接调用**，把返回值存到 `IA` |

再看 [LyraHeroComponent.cpp 第 285～289 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285)。每次初始化执行到这五行，都会依次绑定移动、鼠标视角、摇杆视角、蹲下和自动跑。每次调用 `BindNativeAction`，都会经过同一个第 46 行，各查一个标签。

<details>
<summary>还想往前追，谁启动了 InitializePlayerInput？</summary>

在 [HandleChangeInitState 第 145～171 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L145)，英雄组件从 `InitState_DataAvailable` 进入 `InitState_DataInitialized`。这条路径上，找到玩家控制器且角色已有输入组件时，第 171 行调用 `InitializePlayerInput(Pawn->InputComponent)`。

进入这个方法后，[第 246～250 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L246) 从角色数据取出 `PawnData->InputConfig`，[第 274 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L274) 把传入的玩家输入组件转换成 `ULyraInputComponent`，保存为 `LyraIC`。这就对应上了第 285 行开头的两个变量。

</details>

[回到第 28 课](../从零开始/28_怎么用InputTag.Move找到IA_Move_LyraInputConfig.cpp.md) · [学习目录](../../../00_学习目录.md)
