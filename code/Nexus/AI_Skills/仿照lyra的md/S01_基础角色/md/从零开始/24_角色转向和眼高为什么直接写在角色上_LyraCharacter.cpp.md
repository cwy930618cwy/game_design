# 第 24 课 · 转向和眼高为什么直接写在角色上？

[上一课 · 角色蹲伏](23_角色怎么允许蹲下_蹲下后有多高_LyraCharacter.cpp.md) · [学习目录](../../../00_学习目录.md) · [完整 S01 文件速查](../Source/LyraGame/Character/LyraCharacter.cpp.md)

第 23 课你写了 `LyraMoveComp->SetCrouchedHalfHeight(65.0f)`。今天原版 Lyra 又写了 `CrouchedEyeHeight = 50.0f`。为什么这次前面没有 `LyraMoveComp->`？两个高度分别量到哪儿？

**65 是移动组件保存的蹲伏胶囊体半高。50 是角色自己保存的蹲伏眼高。** 写代码时先看这个值归谁管。

## 1. 今天加五行，位置换到相机后面

在 Rider 按 `Ctrl+P` 搜 `LyraCharacter.cpp`，打开[手写练习的第 82 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L82)。找到 `CameraComponent->SetRelativeLocation(...)`，在它下面、构造函数最后一个 `}` 上面插入这五行。

    // 上下看时，角色整体保留自己的俯仰角。
    bUseControllerRotationPitch = false;

    // 左右转动视角时，让角色整体跟随控制器的水平朝向。
    bUseControllerRotationYaw = true;

    // 视角左右侧倾时，角色整体保留自己的翻滚角。
    bUseControllerRotationRoll = false;

    // 设置站立时的默认眼高，从碰撞胶囊中心向上量 80 厘米。
    BaseEyeHeight = 80.0f;

    // 设置蹲伏时的眼高，从蹲下后的碰撞胶囊中心向上量 50 厘米。
    CrouchedEyeHeight = 50.0f;

这五行对应[原版 Lyra 第 75～80 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L75)和 [S01 第 56～60 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L56)。这里不用再写 `LyraMoveComp->` 或 `CameraComponent->`，也不用在 `LyraCharacter.h` 里重复声明。

    构造函数末尾的顺序
    ├── 设置蹲伏半高为 65              上一课
    ├── 创建相机并设置相对位置         已经写好，保留
    ├── 设置 Pitch、Yaw、Roll          今天加
    ├── 设置两个眼高                   今天加
    └── }                             原来的右大括号

## 2. 我的头文件里没写这些变量，怎么就能直接用？

沿着你在[第 16 课写的继承关系](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h#L17)往上看，五个成员都能找到。

    APawn                定义三个转向开关和 BaseEyeHeight
      ↓
    ACharacter           又定义了 CrouchedEyeHeight
      ↓
    AModularCharacter    你复制进来的插件父类
      ↓
    ALyraCharacter       你正在写的角色，继承了上面五个成员

原始声明在 [Pawn.h 第 62～70 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Pawn.h#L62)、[Pawn.h 第 98 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Pawn.h#L98)和 [Character.h 第 535 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L535)。

在 `ALyraCharacter` 的构造函数里，`this` 指当前正在创建的角色。`CrouchedEyeHeight = 50.0f;` 和 `this->CrouchedEyeHeight = 50.0f;` 表达的是同一件事。原版省略了 `this->`。

| 你写的代码 | 实际在改谁 |
| --- | --- |
| `LyraMoveComp->SetCrouchedHalfHeight(65.0f)` | 移动组件保存的蹲伏尺寸 |
| `CameraComponent->SetRelativeLocation(...)` | 相机组件的初始相对位置 |
| `CrouchedEyeHeight = 50.0f` | 当前角色从 `ACharacter` 继承的眼高 |

## 3. 为什么上次有个 false，今天又有个 true？

把[你第 58 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L58)和今天的第二行放在一起看。两行都提到了控制器，但读它们的对象不同。

    移动组件    bUseControllerDesiredRotation = false
                └── 关闭移动组件按转速逐渐转向控制器的功能

    角色自己    bUseControllerRotationYaw = true
                └── 角色采用控制器的水平朝向

在原版 Lyra 里，鼠标向右移动，角色跟着向右转。鼠标向上移动，视角可以抬高，整个角色仍然站直。跟踪的是角色整体的旋转，头部和上半身还可以由动画单独控制。

调用顺序是 [Lyra 接收鼠标输入](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L417) → [玩家控制器调用 FaceRotation](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/PlayerController.cpp#L1026) → [角色按三个开关保留或采用对应的角度](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L1067)。

[UE 的 ACharacter 第 72～74 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L72)已经给了相同的三个默认值。原版 Lyra 在自己的构造函数里又明确写了一次，所以补上这三行后，角色的转向表现可以保持原样。

## 4. 蹲下后，65 和 50 从哪儿量？

把蹲下后的胶囊中心当作 0。按当前手写的数值、组件未缩放来算。

    胶囊顶端       +65 cm    ← 上一课 SetCrouchedHalfHeight(65)
                   ↕ 15 cm
    角色眼睛       +50 cm    ← 今天 CrouchedEyeHeight = 50
                   ↕ 50 cm
    胶囊中心         0 cm    ← 两个高度都从这里开始量
                   ↕ 65 cm
    胶囊底端       −65 cm

所以蹲下时胶囊体总高是 `65 × 2 = 130` 厘米，眼睛参考点距胶囊底端是 `65 + 50 = 115` 厘米。

**那原版第三人称镜头用这两个眼高做什么？** 打开 [LyraCameraMode_ThirdPerson.cpp 第 82 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraMode_ThirdPerson.cpp#L82)，只读这一行。

    // 从角色类的默认值中，取蹲伏眼高减去站立眼高，得到镜头需要的高度偏移。
    const float CrouchedHeightAdjustment = TargetCharacterCDO->CrouchedEyeHeight - TargetCharacterCDO->BaseEyeHeight;

`TargetCharacterCDO` 是这个角色类的默认对象。按今天的值计算，`50 − 80 = −30` 厘米。这个数用于[第三人称镜头的蹲伏偏移](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Camera/LyraCameraMode_ThirdPerson.cpp#L40)。它和第 17 课写的 `FVector(-300, 0, 75)` 分别参与不同步骤，不能把相机位置里的 75 直接改成 50。

<details>
<summary>为什么按原版顺序先设 65，再设 50？</summary>

[SetCrouchedHalfHeight 第 3143～3150 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3143)会保存半高。此时如果已经有关联的角色，它还会请角色重新计算蹲伏眼高。[UE 默认算法](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L504)取半高的 80%，也就是 `65 × 0.8 = 52` 厘米。Lyra 随后显式设置自己的 `50` 厘米。沿用原版顺序，就能让这次构造最后采用 Lyra 指定的值。

</details>

**保存 `LyraCharacter.cpp` 就完成了。** 今天只写第 1 节的五行，不用打开蓝图或编译。原版在创建相机之前还有[角色扩展组件](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L64)，手写项目还没有这个类，后面学到它再回到相机前补上。

[下一课 · 同一个按键怎么切换蹲下和起身？](25_同一个按键怎么切换蹲下和起身_ToggleCrouch.md)
