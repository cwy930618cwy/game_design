# 第 27 课答疑 · LyraInputConfig.h 怎么用？从角色配置找到 IA_Move

[想跟着点鼠标配一遍？打开 UE 编辑器实操](./27补充_在UE里一步步配置移动输入_LyraInputConfig.md)

[回到第 27 课](../从零开始/27_按W移动时IA_Move和InputTag.Move怎么连起来_LyraInputConfig.h.md) · [打开你写的头文件](../../../../学习仿照lyra项目/Source/LyraGame/Input/LyraInputConfig.h) · [学习目录](../../../00_学习目录.md)

假设你在写英雄的移动逻辑。**你手里只有 `InputTag.Move`，怎么拿到对应的动作 `IA_Move`？** 这就是你在 [第 45 行](../../../../学习仿照lyra项目/Source/LyraGame/Input/LyraInputConfig.h#L45) 声明的方法要解决的问题。

## 1. 先看两行代码怎么用

假设英雄组件已经拿到了角色数据 `PawnData`，里面选好了输入配置。下面把原版分散在两处的取值和查询放在一起，方便看清每一步的结果。

    // 从这个角色的数据里取出输入配置。原版射击英雄这里拿到的是 InputData_Hero。
    const ULyraInputConfig* InputConfig = PawnData->InputConfig;

    // 传入移动标签，从这份配置中取回移动动作。这次 IA 指向 IA_Move。
    const UInputAction* IA = InputConfig->FindNativeInputActionForTag(LyraGameplayTags::InputTag_Move);

可以把第二行读成一句话。**去 `InputData_Hero` 里，找到标签等于 `InputTag.Move` 的那一行，把同一行的动作交给我。**

    输入配置 InputData_Hero
    ┌──────────────────────┬──────────────────┐
    │ Input Tag            │ Input Action     │
    ├──────────────────────┼──────────────────┤
    │ InputTag.Move        │ IA_Move          │  ← 这次找到这一行
    │ InputTag.Look.Mouse  │ IA_Look_Mouse    │
    └──────────────────────┴──────────────────┘
              ↑                     ↓
          传进来的标签           返回的动作

假如只把参数换成 `LyraGameplayTags::InputTag_Look_Mouse`，同一份配置、同一个方法，拿到的就是 `IA_Look_Mouse`。这两行配对来自原版 Lyra。

**这两行 C++ 只用来读，不用抄进头文件。** 你已经写好了声明。查找方法的实现会写在 `LyraInputConfig.cpp`，本例用原版工程里已经配好的数据讲用法。

## 2. 打开原版 Lyra，看看这两个值是谁填的

在本机 `LyraStarterGame` 的内容浏览器里按下面的顺序看。两个资产都已存在，打开查看即可。

**第一步，查看角色选了哪份输入配置。**

1. 在内容浏览器的「设置」里勾选「显示插件内容」。
2. 在左侧找到 `ShooterCore` 插件的内容目录，进入 `Game`，双击 [HeroData_ShooterGame](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Game/HeroData_ShooterGame.uasset)。
3. 在详情面板里搜 `Input Config`，看右边选中的资产。

    HeroData_ShooterGame
    └── Input Config       [ InputData_Hero ]   ← 第一行代码读的就是这个格子

这个格子来自 [LyraPawnData.h 第 49 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnData.h#L49)。`PawnData` 指向这份角色数据，`PawnData->InputConfig` 就是取出格子里选好的资产。

**第二步，查看这份配置把移动标签配给了谁。**

1. 回到项目的 `Content → Input`，双击 [InputData_Hero](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Input/InputData_Hero.uasset)。
2. 展开 `Native Input Actions`，找到动作是 `IA_Move` 的那一项，点左边的小三角展开。
3. 把展开后的两个格子和你写的变量对照起来。

    InputData_Hero                            你写的 LyraInputConfig.h
    └── Native Input Actions                  第 49 行  NativeInputActions
        └── IA_Move 这一项                    第 20 行  FLyraInputAction
            ├── Input Action  [ IA_Move ]     第 27 行  InputAction
            └── Input Tag     [ InputTag.Move ] 第 31 行  InputTag

你在 [第 36 行](../../../../学习仿照lyra项目/Source/LyraGame/Input/LyraInputConfig.h#L36) 写的 `ULyraInputConfig` 决定这种资产里有哪些字段。`InputData_Hero` 是用这个类型创建并填好值的一份资产。标签本身是你在 [LyraGameplayTags.cpp 第 22 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.cpp#L22) 登记的，`InputTag_Move` 是代码里的变量名，`InputTag.Move` 是编辑器里显示的标签值。

## 3. 拿到 IA_Move，怎么让它调用移动方法？

看原版 [LyraHeroComponent.cpp 第 285 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285)。英雄在初始化玩家输入时，把查询和绑定一起交给 `LyraIC` 这个输入组件。下面把原来的一行拆开。

    // 让输入组件找到移动动作，并把它的触发事件绑定到当前英雄组件的移动方法。
    LyraIC->BindNativeAction(
        // 去哪份配置里找？这里是 InputData_Hero。
        InputConfig,
        // 找哪一行？输入标签为 InputTag.Move 的那一行。
        LyraGameplayTags::InputTag_Move,
        // 什么时候调用？增强输入判定动作触发时。
        ETriggerEvent::Triggered,
        // 调用谁的方法？当前英雄组件。
        this,
        // 调用哪个方法？英雄组件的 Input_Move。
        &ThisClass::Input_Move,
        // 原版额外提供的开关。没找到动作时不打印错误。
        false);

**这行代码里没出现 `FindNativeInputActionForTag`，它藏在哪儿？** 点进 [LyraInputComponent.h 第 46～48 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L46)。下面就是原版输入组件内部用到你这个文件的地方。

    // 用传进来的标签查动作。查到时 IA 指向对应动作，没查到时返回 nullptr。
    if (const UInputAction* IA = InputConfig->FindNativeInputActionForTag(InputTag, bLogIfNotFound))
    {
        // 把查到的动作、触发时机、接收对象和响应方法交给增强输入系统。
        BindAction(IA, TriggerEvent, Object, Func);
    }

[原版查找方法](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputConfig.cpp#L14) 多了一个日志开关。你的第 27 课沿用 [S01 的单参数版本](../../../../../Source/LyraGame/Input/LyraInputComponent.h#L22)，调用时只传标签，写法就是本文开头的第二行。查找方法没有出参，返回值是动作指针。没有对应动作时，输入组件会跳过这次绑定。

## 4. 最后再按一次 W，分清两个时间

    英雄初始化输入时
    HeroData_ShooterGame → 取出 InputData_Hero
                                    ↓
                           用 InputTag.Move 查表
                                    ↓
                           找到 IA_Move，绑定 Input_Move

    玩家按 W 时
    W → IMC_Default → IA_Move 触发 → Input_Move 收到方向值
                                         ↓
                                  AddMovementInput 请求向前移动

按键映射在 [IMC_Default](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Input/Mappings/IMC_Default.uasset) 里。英雄在 [Input_Move 第 387～399 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L387) 读取方向值，取控制器朝向的前方作为移动方向。

**如果明天想把前进键从 W 换成别的键，改哪里？** 在这个例子里，改 `IMC_Default` 里 `IA_Move` 对应的按键就够了。只要仍然用 `IA_Move`，你写的 `LyraInputConfig.h`、配置中的移动配对和 `Input_Move` 都可以继续用。
