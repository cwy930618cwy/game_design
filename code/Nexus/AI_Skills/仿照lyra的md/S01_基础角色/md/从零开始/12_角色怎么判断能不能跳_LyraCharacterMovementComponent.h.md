# 第 12 课 · 角色怎么判断能不能跳？

[上一课 · LyraGameInstance.cpp](11_四个初始化阶段怎么排序_LyraGameInstance.cpp.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/Character/LyraCharacterMovementComponent.h.md)

**今天只做一件事，声明 Lyra 的角色移动组件，让它能回答“当前的移动状态允许尝试跳跃吗？”** 这个方法叫 `CanAttemptJump()`。

## 1. 为什么从 GameInstance 写到移动组件？

上节课，游戏实例给所有角色组件登记了一套初始化顺序。现在开始写每个角色自己身上的组件。它们之间没有“`Init()` 接着调用 `CanAttemptJump()`”这一步。

假设你在关卡里放了两个英雄。两人共用同一套初始化顺序，但一个可以站在地上，另一个可以正在下落。

    一次单人游戏
    ├── 游戏实例                     登记大家共用的初始化顺序
    ├── 英雄 A
    │   └── A 的移动组件             当前站在地上
    └── 英雄 B
        └── B 的移动组件             当前正在下落

UE 自带的 `UCharacterMovementComponent` 已经能处理行走、重力和碰撞。Lyra 继承这个类，保留这些能力，同时可以改动某一条规则。比如 UE 默认的移动组件会检查角色是否想蹲下，Lyra 在跳跃判断里去掉了这一项。具体判断留到下一课。

## 2. 新建一个头文件

1. 在代码编辑器里打开手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)。
2. 右键 **LyraGame** → 新建文件夹 → 输入 `Character`，和 `System` 平级。
3. 右键 **Character** → 新建文件 → 输入 `LyraCharacterMovementComponent.h`。

新文件放在这里。目录图只列出这两课用到的文件夹。

    学习仿照lyra项目/Source/LyraGame/
    ├── System/
    │   ├── LyraGameInstance.h
    │   └── LyraGameInstance.cpp
    └── Character/
        └── LyraCharacterMovementComponent.h    今天只写这个

下面是完整头文件，从版权注释开始，最后一行是 `};`。

    // 版权归 Epic Games 所有，保留所有权利。

    // 避免在同一个编译单元里重复包含这个头文件。
    #pragma once

    // 引入 UE 自带的角色移动组件，作为下面这个类的父类。
    #include "GameFramework/CharacterMovementComponent.h"

    // 由 UE 的头文件工具自动生成，放在本文件所有 #include 的最后。
    #include "LyraCharacterMovementComponent.generated.h"

    // 沿用 UE 的移动模拟，让 Lyra 可以单独调整跳跃条件。
    UCLASS(MinimalAPI, Config=Game)
    class ULyraCharacterMovementComponent : public UCharacterMovementComponent
    {
        // 接入 UE 为这个类生成的代码。
        GENERATED_BODY()

    public:
        // 角色检查跳跃条件时调用。无入参、无出参。
        // 返回 true 表示移动状态允许继续检查，false 表示这次不能跳。
        LYRAGAME_API virtual bool CanAttemptJump() const override;
    };

`LyraCharacterMovementComponent.generated.h` 不用自己建。父类来自你在 [第 03 课第 19 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L19) 已经添加的 `Engine` 模块。

## 3. 和上一次写的 Init() 放在一起看

    // 第 10 课，UE 让游戏实例执行初始化。
    LYRAGAME_API virtual void Init() override;

    // 第 12 课，角色询问移动组件，当前状态是否允许尝试跳跃。
    LYRAGAME_API virtual bool CanAttemptJump() const override;

两行都重写了父类已有的方法。今天重点看 `bool` 和 `const`。

| 写法 | 在这行里是什么意思 |
| --- | --- |
| `bool` | 把判断结果交还给角色。返回值只能是 `true` 或 `false`。 |
| `CanAttemptJump()` | 空括号表示不用传参数。角色调用自己身上的移动组件，组件可以读取自身的移动状态。 |
| `const` | 这次调用只查询状态，不能通过这个方法直接修改组件的普通成员变量。 |
| `virtual … override` | 父类已经有同名虚函数。即使角色用父类指针调用，只要实际装的是 Lyra 移动组件，就会进入 Lyra 的实现。 |
| `LYRAGAME_API` | 沿用之前的写法，让其他模块也可以访问这个方法。 |

## 4. 谁调用它？返回 true 为什么还可能跳不起来？

打开本机 UE 5.6 的 [Character.cpp 第 310 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L310)。下面这行已经由 UE 写好了，只看，不用抄。

    // 角色拿到自己移动组件的回答，先存到局部变量里。
    bool bJumpIsAllowed = CharacterMovement->CanAttemptJump();

假设英雄只允许跳一次。他已经从地面跳起，松开跳跃键，还没落地又尝试跳第二次。假设其他移动条件都满足。

    角色调用 JumpIsAllowedInternal()
        │
        ├── 问移动组件 CanAttemptJump()
        │       当前处于空中，Lyra 允许继续检查 → true
        │
        └── 角色接着检查剩余次数
                已用 1 次 < 最多 1 次？ → false
                这次不能再跳

所以 `CanAttemptJump()` 回答的是移动状态这一项。**它返回 `true` 时，角色还要检查跳跃次数等条件。** 这个例子只解释判断过程，今天没有绑定跳跃键。

## 5. 写完这个类，角色就自动用上它了吗？

还差一步。以后写 `ALyraCharacter` 的构造函数时，会指定创建默认移动组件所用的类。可以提前看一眼 [完整 S01 的 LyraCharacter.cpp 第 17 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L17)。

    UE 的 ACharacter    创建默认移动组件时使用 UCharacterMovementComponent
    Lyra 的角色         把同一个位置的类型换成 ULyraCharacterMovementComponent

每个角色仍然只有一个默认移动组件。今天保存 `LyraCharacterMovementComponent.h` 就停，下一课写同名 `.cpp` 里的判断。暂时不用编译，也不用给蓝图添加组件。

<details>
<summary>想沿着源码看调用顺序，点这里</summary>

1. [UE 的 CharacterMovementComponent.h 第 1428 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/CharacterMovementComponent.h#L1428) 声明了父类方法。它带有 `const`，所以子类重写时也要保留。
2. [S01 的 LyraCharacter.cpp 第 114～116 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L114) 调用 `JumpIsAllowedInternal()`。[UE 的 Character.cpp 第 307～337 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L307) 先问移动组件，再检查跳跃次数和按住跳跃键的时间。
3. 对照 [UE 默认判断第 1162～1167 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L1162) 和 [原版 Lyra 第 42～47 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacterMovementComponent.cpp#L42)，可以看到 Lyra 去掉了 `!bWantsToCrouch` 这一项。
4. 今天的代码采用 [S01 的头文件](../../../../../Source/LyraGame/Character/LyraCharacterMovementComponent.h)。[原版 Lyra 头文件第 10 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacterMovementComponent.h#L10) 把 `UE_API` 定义为 `LYRAGAME_API`，[第 58 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacterMovementComponent.h#L58) 用它声明同一个方法。本课直接写 `LYRAGAME_API`，只保留 S01 要学的这一个方法。

</details>

[下一课 · 跳起来还在上升，为什么 IsFalling() 也为真？](13_跳起来还在上升为什么IsFalling也为真_LyraCharacterMovementComponent.cpp.md)
