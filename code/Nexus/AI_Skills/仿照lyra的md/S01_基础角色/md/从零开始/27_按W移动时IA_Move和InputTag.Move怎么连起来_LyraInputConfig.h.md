# 第 27 课 · 按 W 移动时，IA_Move 和 InputTag.Move 怎么连起来？

[上一课 · 角色的跳跃判断](26_移动组件允许跳跃为什么蹲着还跳不了_CanJumpInternal_Implementation.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/Input/LyraInputConfig.h.md)

[编辑器实操 · 在 UE 里怎么配移动输入？从空白配置开始填一行](../答疑/27补充_在UE里一步步配置移动输入_LyraInputConfig.md)

[使用例子 · LyraInputConfig.h 怎么用？从角色配置找到 IA_Move](../答疑/27_LyraInputConfig怎么用_从角色配置找到IA_Move.md)

你已经写了 `ToggleCrouch()` 和 `CanJumpInternal_Implementation()`。接下来要让玩家能操作角色。先用第 9 课已经写过的移动标签，把**按键、动作和标签**分清楚。

看原版 Lyra 的两份配置。两边都有 `IA_Move`，这就是它们能连起来的地方。

    IMC_Default      键盘和手柄怎么产生动作？
    W、A、S、D ───────────→ IA_Move ←─────────── 手柄左摇杆
                              │
    InputData_Hero            │ 这个动作在项目里表示什么？
                              └──────────────→ InputTag.Move

**今天只写第二份配置的 C++ 类型。** 文件里没有 `W`，也没有写死 `"IA_Move"`。它定义了两列，让你以后能在数据资产里选一个动作、配一个标签。

## 1. 这次新建 Input 文件夹

在 Rider 的手写项目里找到 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)。右键 `LyraGame` → 新建目录 → 输入 `Input`。再右键新建的 `Input` → 新建文件 → 输入 `LyraInputConfig.h`。

    AI_Skills/学习仿照lyra项目/Source/LyraGame/
    ├── Camera/
    ├── Character/
    ├── Input/                   ← 与 Character 同级
    │   └── LyraInputConfig.h    ← 今天只写这一个头文件
    ├── System/
    ├── LyraGameplayTags.h
    └── LyraGameplayTags.cpp

如果你想先确认依赖，打开自己的 [LyraGame.Build.cs 第 19～21 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L19)。第 3 课已经加过 `Engine`、`GameplayTags` 和 `EnhancedInput`，今天不用改它。

## 2. 先写一行配对长什么样

从新文件第一行开始写。先写到结构体结尾的 `};`。

    // 版权归 Epic Games 所有，保留所有权利。

    // 避免同一个头文件被重复包含。
    #pragma once

    // 引入数据资产父类 UDataAsset，下一段要继承它。
    #include "Engine/DataAsset.h"

    // 引入 FGameplayTag，用来保存输入标签。
    #include "GameplayTagContainer.h"

    // UE 自动生成的头文件，放在本文件所有 #include 的最后。
    #include "LyraInputConfig.generated.h"

    // 前置声明。下面只需要保存输入动作的指针。
    class UInputAction;

    // 输入配置中的一行，把一个输入动作和一个输入标签配成一对。
    USTRUCT(BlueprintType)
    struct FLyraInputAction
    {
        // 接入 UE 为这个结构体生成的代码。
        GENERATED_BODY()

        // 第一列。在数据资产里选择一个输入动作，例如 IA_Move。默认没有选择。
        UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
        TObjectPtr<const UInputAction> InputAction = nullptr;

        // 第二列。在数据资产里选择动作对应的标签，例如 InputTag.Move。
        UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta=(Categories="InputTag"))
        FGameplayTag InputTag;
    };

先读懂这两个变量。`FLyraInputAction` 只描述**一行**，这一行的两个值由配置资产提供。

| 变量名 | 类型 | 原版移动这一行填什么 |
| --- | --- | --- |
| `InputAction` | `TObjectPtr<const UInputAction>` | 选择现成的 [IA_Move 动作资产](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Input/Actions/IA_Move.uasset) |
| `InputTag` | `FGameplayTag` | 选择标签 `InputTag.Move` |

为什么这里用 `FGameplayTag`，没写 `LyraGameplayTags::InputTag_Move`？因为每一行可以填不同的标签。你在[第 9 课第 22 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameplayTags.cpp#L22)登记的 `InputTag.Move` 是其中一个可选值。`Categories="InputTag"` 让编辑器的标签选择器在 `InputTag` 分类下筛选。

## 3. 再写谁把这些行保存起来

接着在**同一个头文件**的 `};` 下方空一行，继续写完下面这段。

    // 输入配置数据资产。多个角色可以引用同一份配置。
    UCLASS(BlueprintType, Const)
    class LYRAGAME_API ULyraInputConfig : public UDataAsset
    {
        // 接入 UE 为这个类生成的代码。
        GENERATED_BODY()

    public:
        // 输入组件绑定动作时调用。入参 InputTag 是要查找的标签，无出参。
        // 返回匹配的输入动作指针，没找到时返回 nullptr。
        UFUNCTION(BlueprintCallable, Category="Lyra|Pawn")
        const UInputAction* FindNativeInputActionForTag(const FGameplayTag& InputTag) const;

        // 保存多行配对。编辑器用每行选中的动作名称作标题，后续由 C++ 绑定响应方法。
        UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta=(TitleProperty="InputAction"))
        TArray<FLyraInputAction> NativeInputActions;
    };

**手写到这里就停。** 两段合起来是本课完整头文件。`FindNativeInputActionForTag` 末尾的分号要保留，下一课在同名 `.cpp` 里写查找过程。

## 4. 两个类型怎么一起用？

看本机原版 [InputData_Hero](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Input/InputData_Hero.uasset) 的 `Native Input Actions`。下面摘出四行，核对时看列名即可。

    ULyraInputConfig             一种配置资产的类型
    └── InputData_Hero           原版已经填好的一份配置
        └── NativeInputActions   装着多行的数组
            ┌──────────────────┬─────────────────────┐
            │ InputAction      │ InputTag            │
            ├──────────────────┼─────────────────────┤
            │ IA_Move          │ InputTag.Move       │ ← 一个 FLyraInputAction
            │ IA_Look_Mouse    │ InputTag.Look.Mouse │
            │ IA_Look_Stick    │ InputTag.Look.Stick │
            │ IA_Crouch        │ InputTag.Crouch     │
            └──────────────────┴─────────────────────┘

- `UInputAction` 表示一个增强输入动作。`IA_Move` 是其中一份动作资产。
- `FLyraInputAction` 比它多保存一个标签，把两列配成一行。
- `TArray<FLyraInputAction>` 让同一份配置能保存很多行。`NativeInputActions` 是这个数组的变量名。

表中是**原版 Lyra** 的资产名。手写项目目前只有代码和插件。你已经登记了移动、鼠标视角和摇杆视角三个输入标签，蹲伏这一行先用来读原版，不用补资产或新标签。

## 5. 谁拿着 InputTag.Move 来查？查到以后呢？

分两个时间看。**初始化时查一次并绑定，按 W 时触发已经绑定的动作。**

    原版英雄初始化时
    LyraHeroComponent 用 InputTag_Move 请求绑定 Input_Move
         ↓
    LyraInputComponent 调 FindNativeInputActionForTag，传入 InputTag.Move
         ↓
    在 NativeInputActions 里找到这一行，返回 IA_Move
         ↓
    把 IA_Move 的 Triggered 事件绑定到 Input_Move

    玩家按 W 时
    IMC_Default 让 IA_Move 产生向前的输入
         ↓
    触发已经绑定的 Input_Move，角色收到向前移动的请求

打开 [LyraHeroComponent.cpp 第 285 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L285)看传入的标签和响应方法，再到 [LyraInputComponent.h 第 46～48 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputComponent.h#L46)看查找与绑定。最后看 [Input_Move 第 397～399 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L397)，英雄把向前的输入交给 `AddMovementInput`。键盘对应哪个动作由 [IMC_Default](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Input/Mappings/IMC_Default.uasset) 配置。

<details>
<summary>对照原版和 S01，为什么原版头文件更长？</summary>

- [原版第 19～31 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputConfig.h#L19)定义一行配对。[第 38～60 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Input/LyraInputConfig.h#L38)定义配置类，包含普通动作和技能动作两组数组。
- 本课沿用 [S01 的 LyraInputConfig.h](../../../../../Source/LyraGame/Input/LyraInputConfig.h)，先学 `NativeInputActions`，暂不引入技能输入、显式构造函数和查找失败日志开关。因此手写版查找方法只接收一个标签参数。
- `const FGameplayTag& InputTag` 表示只读引用传入标签。返回值 `const UInputAction*` 允许读取动作，末尾的 `const` 表示查找不会修改这份配置。
- UE 类型可以对照 [UInputAction](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/EnhancedInput/Source/EnhancedInput/Public/InputAction.h#L55)、[FGameplayTag](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/GameplayTags/Classes/GameplayTagContainer.h#L53) 和 [UDataAsset](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Engine/DataAsset.h#L20)。

</details>

**保存 `LyraInputConfig.h` 即可。** 今天不改角色代码，不建蓝图或数据资产，也不用编译。下一课让 `FindNativeInputActionForTag` 真正按标签查找动作。

[下一课 · 怎么用 InputTag.Move 找到 IA_Move？](28_怎么用InputTag.Move找到IA_Move_LyraInputConfig.cpp.md)
