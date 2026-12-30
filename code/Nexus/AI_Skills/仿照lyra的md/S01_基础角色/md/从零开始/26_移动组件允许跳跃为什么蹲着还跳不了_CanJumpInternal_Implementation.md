# 第 26 课 · 移动组件允许跳跃，为什么蹲着还跳不了？

[上一课 · 切换蹲伏](25_同一个按键怎么切换蹲下和起身_ToggleCrouch.md) · [学习目录](../../../00_学习目录.md) · [角色头文件速查](../Source/LyraGame/Character/LyraCharacter.h.md) · [角色实现速查](../Source/LyraGame/Character/LyraCharacter.cpp.md)

假设英雄已经蹲在平地上，头顶有空间，还有一次跳跃机会。你在[第 13 课写的移动组件](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacterMovementComponent.cpp#L8)允许尝试跳跃。可按当前手写角色的代码，调用 `CanJump()` 会先得到 `false`。

**原因在角色父类里。角色一看自己正蹲着，就提前返回了。你写的移动组件还没被问到。**

## 1. 先看拦住角色的那一行

打开 UE 的 [Character.cpp 第 302～305 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L302)。只读下面这句。

    // UE 默认先要求角色没有蹲下，再检查移动状态和跳跃次数。
    return !IsCrouched() && JumpIsAllowedInternal();

把蹲着的英雄代进去。

    IsCrouched()     → true     已经蹲下
    !IsCrouched()    → false    前面的 ! 把答案取反

    return false && JumpIsAllowedInternal();
           └─ 左边已经是 false，右边根本不会执行

这叫 `&&` 的短路求值。原版 Lyra 在 [LyraCharacter.cpp 第 461～465 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L461)重写了这个方法，只保留右边的检查。今天就补这一处。

## 2. 在 LyraCharacter.h 里加一个声明

在 Rider 按 `Ctrl+P` 搜 `LyraCharacter.h`，选[手写练习的这份](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h#L28)。找到第 28 行的 `LYRAGAME_API void ToggleCrouch();`，在它和 `private:` 之间插入下面两行。

    protected:
        // UE 查询当前角色能否跳跃时调用。无入参、无出参，返回角色是否满足跳跃条件。
        virtual bool CanJumpInternal_Implementation() const override;

写完后，三个区域按这个顺序排列。原来的 `ToggleCrouch()` 仍然留在 `public:` 下面。

    public:
        构造函数
        ToggleCrouch()                       英雄组件可以调用它

    protected:
        CanJumpInternal_Implementation()     今天加的内部判断

    private:
        CameraComponent                      保留原来的相机成员

为什么有个长长的 `_Implementation`？看 [UE 的 Character.h 第 754～757 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L754)。`CanJumpInternal` 是 UE 的 `BlueprintNativeEvent` 事件。蓝图可以重写这个事件，C++ 提供的默认实现叫 `CanJumpInternal_Implementation`。外部代码平时调用公开的 `CanJump()`。

`const` 表示这个方法只查询角色状态。`override` 让编译器检查我们是否正确重写了父类方法。原版 [LyraCharacter.h 第 190 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L190)省略了 `override`，本课按 [S01 第 38 行](../../../../../Source/LyraGame/Character/LyraCharacter.h#L38)显式写出来。

## 3. 在 LyraCharacter.cpp 末尾加一个方法

按 `Alt+O` 切到 [LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L101)。找到 `ToggleCrouch()` 最后那个 `}`，在它**后面**空一行，写下这段。

    // UE 查询角色能否跳跃时调用。无入参、无出参，返回引擎其余跳跃条件的判断结果。
    bool ALyraCharacter::CanJumpInternal_Implementation() const
    {
        // 沿用 UE 的移动状态、跳跃次数和按住时间检查，去掉角色层的蹲伏限制。
        return JumpIsAllowedInternal();
    }

这段和 [S01 第 114～117 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L114)一致。`JumpIsAllowedInternal()` 已由父类 `ACharacter` 实现，你可以直接调用，不用再写一份。

**为什么不写 `return Super::CanJumpInternal_Implementation();`？** 那样会重新执行第 1 节带有 `!IsCrouched()` 的整句判断。直接调用 `JumpIsAllowedInternal()`，刚好从下一步继续。

## 4. 回头看，第 13 课和今天分别改了哪里？

| 谁在检查 | UE 原来会拦住什么 | 手写项目在哪里改 |
| --- | --- | --- |
| 角色 | [已经蹲下](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L304)，即 `IsCrouched()` 为真 | 今天，`ALyraCharacter::CanJumpInternal_Implementation()` |
| 移动组件 | [仍希望保持蹲伏](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L1165)，即 `bWantsToCrouch` 为真 | 第 13 课，[ULyraCharacterMovementComponent::CanAttemptJump()](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacterMovementComponent.cpp#L8) |

再用开头的英雄走一次。下面沿原版 Lyra 的 C++ 默认流程，假设蓝图没有另外重写这个判断。

    原版跳跃技能  CanActivateAbility()
        ↓ 调用 LyraCharacter->CanJump()
    UE 角色       CanJump() → CanJumpInternal()
        ↓ 进入今天写的 C++ 实现
    Lyra 角色     CanJumpInternal_Implementation()
        ↓ 交给父类已有的 JumpIsAllowedInternal()
    UE 角色       CharacterMovement->CanAttemptJump()
        ↓ 进入第 13 课写的移动组件
    Lyra 移动组件  在地面且允许尝试跳跃，返回 true
        ↓ 回到 UE 角色继续检查
    UE 角色       跳跃次数和按住时间也满足，返回 true 给技能

点开[原版技能第 28 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/AbilitySystem/Abilities/LyraGameplayAbility_Jump.cpp#L28) → [UE 第 299 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L299) → [原版 Lyra 第 464 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L464) → [UE 第 310～337 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L310)，就能对上这张图。

## 5. 返回 true 后，谁让英雄站起来跳？

今天写的方法只回答“能跳吗”。原版技能还要通过其他激活条件。等技能执行到 [CharacterJumpStart() 第 49～58 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/AbilitySystem/Abilities/LyraGameplayAbility_Jump.cpp#L49)，本地控制且尚未按下跳跃标记的角色才会收到这两个请求。

    // 先请求解除蹲伏。
    LyraCharacter->UnCrouch();

    // 再请求起跳。
    LyraCharacter->Jump();

这两句只读，不要写进今天的判断函数。手写项目还没有接入原版的输入和跳跃技能。

**本课进度**　保存 `LyraCharacter.h` 和 `LyraCharacter.cpp` 即可，不用打开蓝图或编译。

<details>
<summary>第 25 课回看 · 相机代码的顺序和注释</summary>

`ToggleCrouch()` 的声明和实现都与本课使用的 S01 一致。你当前[第 93～97 行的相机代码](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L93)仍排在转向和眼高之后，当前这几行没有相互依赖。要和[原版第 72～80 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L72)逐行对齐，可以将这两句连同注释移到 `SetCrouchedHalfHeight(65.0f);` 后、三个转向开关前。相机注释里写的“头文件第 30 行”也已过时，改成“把指针保存到角色的 CameraComponent 成员”就不怕行号变化了。

</details>

[下一课 · 按 W 移动时，IA_Move 和 InputTag.Move 怎么连起来？](27_按W移动时IA_Move和InputTag.Move怎么连起来_LyraInputConfig.h.md)
