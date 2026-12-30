# 第 13 课 · 跳起来还在上升，为什么 IsFalling() 也为真？

[上一课 · 移动组件头文件](12_角色怎么判断能不能跳_LyraCharacterMovementComponent.h.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/Character/LyraCharacterMovementComponent.cpp.md)

[先看白话版 · 这一行 return 到底在判断什么？站着和游泳各算一次](../答疑/13_这一行return到底在判断什么_站着和游泳各算一次.md)

[再看一个例子 · 岸上跳了一次，半空中返回 true 为什么还跳不起来？](../答疑/13补充_岸上跳了一次_半空还能不能再跳.md)

[跟着源码算一遍 · 次数在哪里扣？怎么改成三段跳？](../答疑/13补充2_跳跃次数在哪里扣_true为什么没跳_怎么设置三段跳.md)

**UE 在角色起跳时就把移动模式切换成 `MOVE_Falling`。** 从向上跳起到向下落地之前，普通跳跃的这两段都在这个模式里。`IsFalling()` 查的是移动模式，光看这个函数没法判断角色正在上升还是下降。

## 1. 把昨天声明的函数写出来

打开你手写的 [LyraCharacterMovementComponent.h 第 22 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacterMovementComponent.h#L22)。昨天你写了这句，留在原处就好。

    // 角色询问移动组件，当前状态允许尝试跳跃吗？
    LYRAGAME_API virtual bool CanAttemptJump() const override;

今天在 [Source/LyraGame/Character](../../../../学习仿照lyra项目/Source/LyraGame/Character/) 文件夹上右键 → 新建文件 → 输入 `LyraCharacterMovementComponent.cpp`。和上面的 `.h` 放在一起。

**新文件只写下面这一段**，从版权注释开始，到最后一个 `}` 结束。

    // 版权归 Epic Games 所有，保留所有权利。

    // 引入第 12 课的类声明。
    #include "LyraCharacterMovementComponent.h"

    // 角色检查跳跃条件时调用。无入参、无出参。
    // 返回 true 表示移动状态允许继续检查，false 表示这次不能跳。
    bool ULyraCharacterMovementComponent::CanAttemptJump() const
    {
        // 组件允许跳跃，并且角色处于地面移动模式或普通跳跃的空中模式。
        return IsJumpAllowed() && (IsMovingOnGround() || IsFalling());
    }

对照头文件看，`ULyraCharacterMovementComponent::` 指明这个方法属于哪个类。`bool` 和末尾的 `const` 都保留。`virtual` 和 `override` 已经写在类里的声明上，写实现时不用再写。

## 2. 这一行到底怎么算？

先把整行读成一句话。**允许跳跃，并且满足“在地面上”或“处于 Falling 模式”中的任意一项。**

    IsJumpAllowed()  &&  (IsMovingOnGround()  ||  IsFalling())
    当前允许跳跃      并且   处于地面移动模式      或者  处于 Falling 模式

    第一步   IsJumpAllowed() 允许跳跃吗？
             ├── 否 → 返回 false，到此结束
             └── 是 → 第二步   IsMovingOnGround() 在地面模式吗？
                              ├── 是 → 返回 true，到此结束
                              └── 否 → 第三步   返回 IsFalling() 的结果

这就是 `&&` 和 `||` 的短路规则。一旦可以确定答案，后面的函数就不用再调用了。

### 三个函数都没传参数，它们从哪里拿数据？

它们都是从父类继承来的成员函数。英雄 A 的组件调用时，读取的就是英雄 A 这份组件里的数据。三个函数都没有入参和出参，都会返回一个 `bool`。

| 函数 | 它查看的数据 | 容易误解的地方 |
| --- | --- | --- |
| `IsJumpAllowed()` | 角色是否具备跳跃能力，以及当前移动状态是否允许跳跃 | 剩余跳跃次数由角色另外检查 |
| `IsMovingOnGround()` | 移动模式是否为 `MOVE_Walking` 或 `MOVE_NavWalking`，并且有正在更新的组件 | 站在地面上不动，速度为零，也能返回 `true` |
| `IsFalling()` | 移动模式是否为 `MOVE_Falling`，并且有正在更新的组件 | 它没有检查竖直速度的正负 |

## 3. 把同一个英雄放进四种场景

假设角色的移动组件工作正常，`IsJumpAllowed()` 都返回 `true`。表里的“跳过”表示本次表达式已经得出了结果。

| 英雄的状态 | IsMovingOnGround() | IsFalling() | CanAttemptJump() |
| --- | --- | --- | --- |
| 站在地上，处于 Walking | `true` | 跳过 | `true` |
| 刚跳起，正在上升 | `false` | `true` | `true` |
| 越过最高点，正在下降 | `false` | `true` | `true` |
| 正在游泳，处于 Swimming | `false` | `false` | `false` |

看第二行。UE 的 [DoJump 第 1150～1154 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L1150) 在普通重力下设置起跳速度，紧接着就切换到 `MOVE_Falling`。它不会等角色越过最高点再切换。

    站在地上       起跳上升       最高点       向下落       落地站稳
    Walking   →    Falling   →   Falling  →   Falling   →   Walking

**允许继续检查，为什么没获得二段跳？** 假设英雄最多跳一次，已经用掉一次，松开按键后还在空中又请求起跳。移动组件这一关可以返回 `true`，但角色接下来检查 `1 < 1`，结果为 `false`。所以这次跳不起来。

## 4. Lyra 为什么要自己写这一行？

UE 默认实现还要求 `!bWantsToCrouch`，意思是“当前没有请求蹲下”。Lyra 在移动组件里去掉了这个限制，保留跳跃能力和移动模式的判断。这样即使角色正请求蹲下，也可以继续检查其他跳跃条件。

**保存 `LyraCharacterMovementComponent.cpp` 就停。** 这次只写判断函数。S01 还没有绑定跳跃输入，写完这行也不会自动让空格键触发跳跃。不用打开 UE 或编译。

<details>
<summary>想顺着源码找调用位置，点这里</summary>

1. [S01 的 LyraCharacter.cpp 第 114～116 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L114) 调用 `JumpIsAllowedInternal()`。[UE 的 Character.cpp 第 310 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L310) 调用今天写的 `CanAttemptJump()`，后面继续检查跳跃次数和按键保持时间。
2. [NavMovementComponent.h 第 162 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/NavMovementComponent.h#L162) 里，`IsJumpAllowed()` 会同时检查 `CanEverJump()` 和 `MovementState.bCanJump`。前者的实现见 [NavMovementInterface.h 第 152 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/NavMovementInterface.h#L152)。
3. [CharacterMovementComponent.cpp 第 3739～3747 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3739) 可以直接看到地面和空中两个判断都读取了 `MovementMode`。
4. 对照 [UE 默认实现第 1162 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L1162)、[Lyra 原版第 42 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacterMovementComponent.cpp#L42) 和 [S01 第 6 行](../../../../../Source/LyraGame/Character/LyraCharacterMovementComponent.cpp#L6)。Lyra 保留空中模式，是为了让角色有机会继续检查二段跳和按住跳跃键的时长。

</details>

[下一课 · 知道角色，怎么找到它的相机？](14_知道角色怎么找到它的相机_LyraCameraComponent.h.md)
