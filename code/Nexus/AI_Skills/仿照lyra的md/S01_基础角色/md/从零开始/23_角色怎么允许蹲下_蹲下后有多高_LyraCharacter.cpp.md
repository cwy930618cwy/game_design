# 第 23 课 · 怎么让角色能蹲下？蹲下后有多高？

[上一课 · 横移和转向](22_按D向右移动时角色为什么还能朝前_LyraCharacter.cpp.md) · [学习目录](../../../00_学习目录.md) · [完整 S01 文件速查](../Source/LyraGame/Character/LyraCharacter.cpp.md)

第 18 课你在[手写文件第 28 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L28)设置了站立时的胶囊体，半径 40 厘米，半高 90 厘米。今天让同一个胶囊体在蹲下时变矮。

    站立                         蹲下
       ╭──────╮
       │      │  ↑
       │      │  │                 ╭──────╮
       │  ●   │  │ 180 厘米        │      │  ↑
       │      │  │                 │  ●   │  │ 130 厘米
       │      │  │                 │      │  │
       ╰──────╯  ↓                 ╰──────╯  ↓
    ─────────────────────────────────────────── 地面

**这节课只设置蹲伏规则。** 写完后角色仍然站着。要让他按左 Ctrl 蹲下，还得有输入代码发出请求。

## 1. 在昨天的四行下面，再加三行

按 `Ctrl+P` 打开[手写的 LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L67)。找到第 67 行 `LyraMoveComp->bAllowPhysicsRotationDuringAnimRootMotion = false;`。在它下面、创建相机的注释之前加这三行。

    // 让当前移动组件支持蹲伏。这里只开启能力，角色仍然站着。
    LyraMoveComp->GetNavAgentPropertiesRef().bCanCrouch = true;

    // 允许角色蹲着走下平台边缘，仍然受总开关 bCanWalkOffLedges 控制。
    LyraMoveComp->bCanWalkOffLedgesWhenCrouching = true;

    // 设置蹲伏时的胶囊体半高。传入 65 厘米，无出参、无返回值。
    LyraMoveComp->SetCrouchedHalfHeight(65.0f);

对应[原版 Lyra 第 60～62 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L60)和 [S01 第 46～48 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L46)。继续用[第 37 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L37)已经取出的 `LyraMoveComp`。不用新建文件，也不用改头文件。

## 2. 第一行为什么前面用箭头，后面用点？

    LyraMoveComp -> GetNavAgentPropertiesRef() . bCanCrouch = true
         ①                    ②                      ③

1. `LyraMoveComp` 是指向移动组件的指针，所以用 `->` 调用它的方法。
2. [GetNavAgentPropertiesRef()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/NavMovementComponent.h#L153) 不需要传参，返回 `FNavAgentProperties&`。末尾的 `&` 表示引用，你拿到的是组件里原来那份移动能力配置。
3. 通过引用用 `.` 访问里面的 `bCanCrouch`，把它设为 `true`。修改直接生效，不用再把配置传回去。

名字里有 `Nav`，玩家控制的角色为什么也要改它？看 [UE 的 CanEverCrouch() 第 149 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/NavMovementInterface.h#L149)，它读的正是你刚写进去的值。

    // UE 查询这个移动组件是否支持蹲伏。无入参，返回允许与否。
    FORCEINLINE virtual bool CanEverCrouch() const { return GetNavAgentPropertiesRef().bCanCrouch; }

## 3. 第二行和第三行各管什么？

**蹲着走到平台边缘。** [UE 的 CanWalkOffLedges()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L5276) 先看蹲伏时有没有额外限制，再看总开关 `bCanWalkOffLedges`。UE 默认[总开关开、蹲伏开关关](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L754)。Lyra 把蹲伏开关也打开了，所以正常行走时能走下去的边缘，蹲着也允许走下去。它不会主动让角色跳下去。

**蹲下后能变多矮。** 看 [SetCrouchedHalfHeight()](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3143)，构造时先记下目标半高。真正蹲下时，[UE 第 3194～3195 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3194)才调整胶囊体，并保留原来的半径。

| 当前手写角色，未缩放 | 半径 | 半高 | 总高度 |
| --- | ---: | ---: | ---: |
| 站立，来自 `InitCapsuleSize(40.0f, 90.0f)` | 40 cm | 90 cm | 180 cm |
| 蹲伏，来自 `SetCrouchedHalfHeight(65.0f)` | 40 cm | 65 cm | 130 cm |

**半高减少 25 厘米，总高度减少 50 厘米。** 这里的 65 指碰撞胶囊从中心到顶端的距离。镜头高度由其他设置控制。

## 4. 原版 Lyra 按下左 Ctrl 后，谁让角色真的蹲下？

拿原版射击英雄站在平地上、第一次按下左 Ctrl 的情况来读。跟着左边的方法名往下找，右边是每一步做的事。

    英雄组件  Input_Crouch()                       收到蹲伏输入
                  ↓
    Lyra 角色 ToggleCrouch()                       站着且在地面，调用 Crouch()
                  ↓
    UE 角色   ACharacter::Crouch()                 条件允许，记下 bWantsToCrouch = true
                  ↓
    移动组件  UpdateCharacterStateBeforeMovement() 移动前检查请求和当前状态
                  ↓
    移动组件  UCharacterMovementComponent::Crouch() 调整胶囊体，标记已蹲下

这里有两个同名的 `Crouch()`。**角色先提请求，移动组件再执行。** 以后你在 Rider 里看到下面三个名字，就能分清它们所在的步骤。

| 名字 | 回答的问题 | 到哪里看 |
| --- | --- | --- |
| `bCanCrouch` | 这个角色具备蹲伏能力吗？ | [本课第一行的原版写法](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L60) |
| `bWantsToCrouch` | 角色现在想蹲下吗？ | [UE 角色第 446 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L446) |
| `IsCrouched()` | 角色现在已经蹲下了吗？ | [移动组件第 3224 行设置状态](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3224)，[Lyra 第 430 行读取状态](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L430) |

跟读原版可以从 [Input_Crouch 第 455 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L455) → [ToggleCrouch 第 426～438 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L426) → [UE 角色的 Crouch](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L440) → [移动前检查第 3407～3409 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3407) → [移动组件的 Crouch](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3158) 依次打开。

**本课只写第 1 节的三行。** 保存 `LyraCharacter.cpp` 就完成了。原版的[蹲伏输入绑定](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L288)和 `ToggleCrouch()` 留到后面，今天不用打开蓝图或编译。

[下一课 · 转向和眼高为什么直接写在角色上？](24_角色转向和眼高为什么直接写在角色上_LyraCharacter.cpp.md)
