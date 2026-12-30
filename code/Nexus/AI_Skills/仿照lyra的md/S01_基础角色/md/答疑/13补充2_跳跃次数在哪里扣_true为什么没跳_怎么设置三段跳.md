# 跳跃次数在哪里扣？为什么返回 true 还跳不起来？怎么改成三段跳？

[回到第 13 课](../从零开始/13_跳起来还在上升为什么IsFalling也为真_LyraCharacterMovementComponent.cpp.md) · [上一份答疑](13补充_岸上跳了一次_半空还能不能再跳.md) · [直接看三段跳设置](#4-怎么给自己的角色设置三段跳)

**你在移动组件里找不到扣次数的代码，因为次数保存在角色 `ACharacter` 身上。** UE 记的是“已经跳了几次”。从地面成功跳起来一次，已用次数就从 0 变成 1。

先看这两个数字。它们的初始值在你本机的 [Character.cpp 第 89～90 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L89)。

    // 最多可以跳几次。UE 默认是 1，设置三段跳时改角色的这个属性。
    JumpMaxCount = 1;

    // 已经用了几次。UE 负责更新这个数。
    JumpCurrentCount = 0;

**剩余次数 = 最多能跳几次 − 已经跳了几次。** 这是方便你理解的算法。下面只看同一个角色从地面起跳、每次按完都松开、落地前再次按下的情况。假设跳跃输入已接好，按住跳跃的最长时间使用默认值 0。

## 1. 第一次起跳，哪里把次数用掉了？

在 UE 的 [Character.cpp 第 1191 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L1191)，找到 `ACharacter::CheckJumpInput()` 里面这句。

    // 成功开始一次新的跳跃，已用次数加 1。
    JumpCurrentCount++;

`++` 就是加 1。这次跳跃前后，两个数字这样变化。

    站在地上        上限 1    已用 0    还剩 1
                                ↓  成功起跳，执行 ++
    跳到半空        上限 1    已用 1    还剩 0

你可能想，为什么不直接写 `JumpMaxCount--`？因为上限要一直保留。落回地面后，只要把已用次数清成 0，就又能从头开始。

## 2. 第二次按，明明返回了 true，谁又说不能跳？

**你那行代码算出 `true` 后，`return` 只结束了 `CanAttemptJump()` 这个小函数。调用它的角色函数还没执行完。** 接下来角色会拿同一个变量，再写入一次判断结果。

先看真实源码中的三句。它们都来自 UE 的 `ACharacter::JumpIsAllowedInternal()`。这里只摘出这次按键会执行的几行，省略外层条件，方便看值怎么变。

    // 第 310 行。角色先把移动组件给的答案暂存起来。
    bool bJumpIsAllowed = CharacterMovement->CanAttemptJump();

    // 第 323 行。再比较已用次数和上限，把比较结果写回同一个变量。
    bJumpIsAllowed = JumpCurrentCount < JumpMaxCount;

    // 第 337 行。角色把最后一次写入的答案返回去。
    return bJumpIsAllowed;

**现在把第二次按键时的数字填进去。** 你已经跳过一次，还没落地。

    第 310 行    bJumpIsAllowed = true       人在空中，移动组件允许继续检查
                       ↓
    第 323 行    bJumpIsAllowed = (1 < 1)    已用 1 次，还小于上限 1 次吗？
                       ↓
                 bJumpIsAllowed = false      1 等于 1，所以不小于 1
                       ↓
    第 337 行    return false                角色最终回答“不能再跳”

这里的 `=` 是赋值，把右边算出的新答案写进左边的变量。**第 323 行把第 310 行存进去的 `true` 覆盖成了 `false`。**

这次没通过，UE 就不会再给角色一次向上的速度，也不会因为这次失败把已用次数加到 2。你看到的现象就是按了一次，角色仍然沿着原来的轨迹运动。

## 3. 换成三段跳，连按四次会怎样？

只把角色的 `JumpMaxCount` 设成 **3**。你在第 13 课写的 [CanAttemptJump()](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacterMovementComponent.cpp#L11) 一行都不用改。

| 第几次按 | 移动组件的回答 | 角色再查次数 | 这次结果 | 已用次数变化 |
| --- | --- | --- | --- | --- |
| 第 1 次，站在地上 | `true` | `0 < 3` 成立 | 从地面起跳 | 0 → 1 |
| 第 2 次，还在空中 | `true` | `1 < 3` 成立 | 在空中再跳一次 | 1 → 2 |
| 第 3 次，还在空中 | `true` | `2 < 3` 成立 | 在空中再跳一次 | 2 → 3 |
| 第 4 次，仍未落地 | `true` | `3 < 3` 不成立 | 跳不起来 | 3 → 3 |
| 落回地面 | — | UE 重置计数 | 下一轮又有 3 次 | 3 → 0 |

**三段跳包含地面那一次。** 地面 1 次加空中 2 次，填 `3`。如果你想地面 1 次加空中 3 次，填 `4`。

现在再看 `IsFalling()` 就好理解了。它让第 2、3 次空中起跳有机会通过移动状态检查。最终能用几次，由角色的 `JumpMaxCount` 控制。

## 4. 怎么给自己的角色设置三段跳？

手写项目还没写到角色类。想看实际应该在哪里填数值，可以对照完整 Nexus 工程。以下是教学步骤，当前没有改动蓝图或代码。

### 给一个角色设置，改蓝图里的属性

1. 在内容浏览器打开 **内容 → Characters → Heroes**。右键 [B_Hero_Default](../Content/Characters/Heroes/B_Hero_Default.uasset.md) → **创建子蓝图类**，或打开你已有的角色子蓝图。
2. 打开子蓝图，点顶部的 **类默认值（Class Defaults）**。这个属性属于角色本身，选中左边的移动组件时会找不到它。
3. 在右侧详情里搜索 **Jump Max Count**，填 **3**。本例让 **Jump Max Hold Time** 保持 **0**。
4. 如果角色已经有跳跃按键，到这里就够了。当前 S01 的 [英雄组件第 166～168 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L166) 只绑定了移动和视角。若你的子蓝图也没绑定跳跃，照下面的最小示例补上输入。

打开子蓝图的 **事件图表**，右键搜索键盘事件 **Space Bar（空格键）**。从两个白色执行引脚分别拖线，搜索角色自带的两个方法，目标都用 `Self`。

    空格键 Pressed   ──→ Jump          按下时请求起跳
    空格键 Released  ──→ Stop Jumping  松开时结束这次按住动作

两个方法都没有额外入参或返回值。它们由 UE 的 [ACharacter 提供](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L711)。这个键盘示例用于理解 UE 的普通跳跃。角色需要由玩家控制，别同时再给同一按键重复绑定跳跃。

### 想用 C++ 设置，放在角色构造函数里

如果希望同类角色默认都能三段跳，等写到 [ALyraCharacter 的构造函数](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L18) 时，可以在它的花括号内加这一句。已有蓝图如果覆盖过默认值，以蓝图里的设置为准。

    // 角色继承自 ACharacter。一次地面起跳，加上两次空中起跳。
    JumpMaxCount = 3;

这是演示如何改成三段跳的例子。`JumpMaxCount` 由父类提供，不用自己再声明一个同名变量，也不用自己写 `JumpCurrentCount++`。

<details>
<summary>想顺着源码查，谁请求起跳、谁给速度、谁加次数、谁清零？</summary>

| 时机 | 本机 UE 5.6 的代码位置 | 做了什么 |
| --- | --- | --- |
| 按下 | [Character.cpp 第 1157～1161 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L1157) | `Jump()` 把 `bPressedJump` 设为 `true`，记下这次请求。 |
| 判断 | [S01 的 LyraCharacter.cpp 第 114～116 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L114) → [UE 的 Character.cpp 第 307～337 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L307) | 先问移动组件，再检查次数。本文的第 2 次按键走第 323 行。 |
| 真正起跳 | [CharacterMovementComponent.cpp 第 1122～1159 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L1122) | `DoJump()` 检查角色的 `CanJump()`。通过且允许向上移动时才处理起跳速度，失败返回 `false`。 |
| 用掉一次 | [Character.cpp 第 1185～1193 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L1185) | `bDidJump` 为真且刚开始新的一跳时，`JumpCurrentCount++`。按住不松时不会每帧都加一次。 |
| 空中松手 | [Character.cpp 第 1163～1167 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L1163) | `StopJumping()` 调用 `ResetJumpState()`。这时还在 `Falling` 模式，已用次数保留。 |
| 正常落地 | [Character.cpp 第 1124～1129 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L1124) → [第 355～366 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L355) | 移动模式切回地面后，`ResetJumpState()` 在第 364 行把 `JumpCurrentCount` 置为 0。 |

你还会在 [第 1182 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L1182) 看到一次 `JumpCurrentCount++`。那是另一种情况，角色直接走下悬崖，人在空中才第一次请求跳跃。UE 会先把地面那次机会计入已用次数。本文从地面正常起跳，所以第一次按键走的是第 1191 行，不会同时扣两次。

</details>
