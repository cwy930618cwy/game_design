# 第 22 课 · 按 D 向右移动时，角色为什么还能朝前？

[上一课 · 地面摩擦与制动](21_松开W后角色怎么停下来_LyraCharacter.cpp.md) · [学习目录](../../../00_学习目录.md) · [完整 S01 文件速查](../Source/LyraGame/Character/LyraCharacter.cpp.md)

在原版 Lyra 射击模式里，保持鼠标不动，只按 D。你可以一边向右横移，一边继续瞄着前方。

    从头顶看，箭头 ↑ 表示角色朝向

          按 D 前                  按住 D 后
             ↑                         ↑
             ●            ────────→    ●
                         位置向右移动

**按 D 给出移动方向。左右移动鼠标改变控制器朝向，角色跟随它左右转。** 这节课说的“朝前”指角色整体的朝向，动画里的头、腰和腿还可以单独转动。

## 1. 今天只加四行

在 Rider 按 `Ctrl+P`，打开[手写的 LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L55)。找到第 55 行 `LyraMoveComp->BrakingDecelerationWalking = 1400.0f;`，在它下面、创建相机的注释之前插入这四行。

    // 关闭移动组件按控制器期望朝向逐渐转身的功能。
    LyraMoveComp->bUseControllerDesiredRotation = false;

    // 关闭移动组件按加速度方向自动转身的功能，让角色可以横移。
    LyraMoveComp->bOrientRotationToMovement = false;

    // 设置移动组件自动转向时的角速度上限，依次为俯仰、偏航、翻滚，单位为度/秒。
    LyraMoveComp->RotationRate = FRotator(0.0f, 720.0f, 0.0f);

    // 动画提供根运动时，跳过移动组件的 PhysicsRotation 转向步骤。
    LyraMoveComp->bAllowPhysicsRotationDuringAnimRootMotion = false;

这四行对应 [原版 Lyra 第 56～59 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L56)和 [S01 第 42～45 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L42)。继续用上一课的 `LyraMoveComp`，不用再取一次组件。**写到这里就够了。** 下面只跟读原版代码。

## 2. 按 D 和动鼠标，分别调用了谁？

打开原版 [LyraHeroComponent.cpp](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L374)，这两个方法在同一个文件里，挨得很近。

    按住 D                                鼠标向右移动
       ↓                                     ↓
    Input_Move()                          Input_LookMouse()
       ↓                                     ↓
    AddMovementInput(...)                 AddControllerYawInput(...)
       ↓                                     ↓
    请求向当前视角的右方移动                请求改变控制器的水平朝向
       ↓                                     ↓
    角色位置向右变化                        角色跟着向右转

**左边看第 388～393 行。** 原版先用控制器的水平朝向算出右方，再把方向和输入量传给角色。

    // 只取控制器的水平角度。即使镜头朝上看，右移方向仍然在水平面上。
    const FRotator MovementRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);

    // 让右方向量跟随控制器的水平朝向，得到本次移动的世界方向。
    const FVector MovementDirection = MovementRotation.RotateVector(FVector::RightVector);

    // 第一个参数是移动方向，第二个参数是左右输入量。这个调用没有返回值。
    Pawn->AddMovementInput(MovementDirection, Value.X);

今天第二个开关 `bOrientRotationToMovement = false` 的作用就在这里。收到向右的移动输入后，移动组件不会为了这次右移把整个角色转向右边。

**右边看[第 417 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L417)。** 同样写着 `Value.X`，这里读的是鼠标输入动作的横向值。

    // 把鼠标左右输入交给控制器，用来更新水平转角。无返回值。
    Pawn->AddControllerYawInput(Value.X);

## 3. 两个转向开关都是 false，鼠标为什么还能转动角色？

看清楚下面两行的左边。它们属于不同对象。

    // 原版第 56 行。移动组件不负责逐渐转向控制器的期望方向。
    LyraMoveComp->bUseControllerDesiredRotation = false;

    // 原版第 76 行。角色本身跟随控制器的水平朝向，本节只读。
    bUseControllerRotationYaw = true;

| 看哪一个开关 | 谁读取它 | 这次会发生什么 |
| --- | --- | --- |
| `bUseControllerDesiredRotation` | 移动组件的 [PhysicsRotation()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L6455) | 关闭这条逐渐转向控制器的路径 |
| `bOrientRotationToMovement` | 同一个 [PhysicsRotation()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L6474) | 关闭朝移动输入方向转身的路径 |
| `bUseControllerRotationYaw` | 角色继承的 [FaceRotation()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L1079) | 允许角色采用控制器传来的水平角度 |

顺着鼠标那一边往下找，[玩家控制器第 1021～1026 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/PlayerController.cpp#L1021)先更新控制器角度，再调用 `P->FaceRotation(ViewRotation, DeltaTime)`。最后由 [Pawn.cpp 第 1096 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L1096)把角度应用到角色。

**你现在还没写 `bUseControllerRotationYaw = true`，没漏。** [UE 父类 ACharacter 第 74 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L74)默认就开启了它。原版 [LyraCharacter.cpp 第 75～77 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L75)在创建相机之后又明确写了一遍。当前手写项目还没绑定玩家输入，上面的按键效果来自原版工程。

## 4. 既然关闭了自动转向，720 还生效吗？

在上面这套配置下，**移动组件的 `PhysicsRotation()` 不会用 720 限制鼠标转身速度**。打开 [UE 第 6457～6459 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L6457)，入口就有这个判断。

    // 两种自动转向都关闭时，直接结束本次自动转向。
    if (!(bOrientRotationToMovement || bUseControllerDesiredRotation))
    {
        return;
    }

今天填的是 `false` 和 `false`，所以运行到 `return` 就退出了。读取转速的 [GetDeltaRotation()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L6470) 在后面。

回想第 19 课，两个地方都写了 `FRotator`，但用它的方法不同。

| 看到的数值 | 含义 |
| --- | --- |
| `SetRelativeRotation(FRotator(0, -90, 0))` | 网格相对父组件的偏航**角度**设为 −90° |
| `RotationRate = FRotator(0, 720, 0)` | 当移动组件负责自动转向时，偏航**角速度上限**为每秒 720° |

举个算术例子。假设自动转向已开启，当前一步用时 1/60 秒，偏航转角上限就是 `720 × 1/60 = 12°`。这只是[引擎如何计算角度上限](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L6420)的例子，今天不需要打开开关。

<details>
<summary>第四行里的动画根运动是什么意思？</summary>

有些动画会通过骨骼根节点带动角色移动或旋转，这叫根运动。看 [UE 第 2942～2948 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L2942)，当动画正在提供根运动且 `bAllowPhysicsRotationDuringAnimRootMotion` 为 `false` 时，UE 会跳过移动组件的 `PhysicsRotation`。动画本身提供的旋转仍可在后面应用。

</details>

**保存 `LyraCharacter.cpp` 即可。** 今天只写第一节的四行，不用打开蓝图或编译。下一段原版代码开始配置蹲伏。

[下一课 · 怎么让角色能蹲下？蹲下后有多高？](23_角色怎么允许蹲下_蹲下后有多高_LyraCharacter.cpp.md)
