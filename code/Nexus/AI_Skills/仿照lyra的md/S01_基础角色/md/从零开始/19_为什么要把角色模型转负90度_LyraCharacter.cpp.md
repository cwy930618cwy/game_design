# 第 19 课 · 为什么要把角色模型转 −90°？

[上一课 · 胶囊体尺寸](18_角色的胶囊体从哪来_怎么改尺寸_LyraCharacter.cpp.md) · [学习目录](../../../00_学习目录.md) · [完整 S01 文件速查](../Source/LyraGame/Character/LyraCharacter.cpp.md)

打开原版 [LyraCharacter.cpp 第 46 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L46)。Lyra 在这行代码旁边写了原因，翻成中文就是**模型导出时以 +Y 为正前方，旋转网格，让它朝向角色的 +X 正前方**。

从头顶往下看，假设纸面上方就是角色的正前方。

    调整前                              调整后
          ↑ 角色前方 +X                       ↑ 角色前方 +X
          │                                  ↑ 模型正脸
          ● ───→ 模型正脸 +Y                  ● ───→ 角色右方 +Y

    角色向前走，模型脸朝右。             角色向前走，模型也朝前。

今天只转角色身上的骨骼网格组件。胶囊体、角色自身和相机的朝向都保持原样。

## 1. 继续写昨天的 LyraCharacter.cpp

按 `Ctrl+P` 搜 `LyraCharacter.cpp`，选[手写练习的这一份](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp)。今天只加三行代码，不用新建 C++ 文件。

**第一处，补一个头文件。** 找到 `#include "Components/CapsuleComponent.h"`，在它下面加这一行。

    // 引入骨骼网格组件的完整定义，下面要设置它的相对旋转。
    #include "Components/SkeletalMeshComponent.h"

**第二处，取出网格，设置朝向。** 找到昨天写的 `CapsuleComp->InitCapsuleSize(40.0f, 90.0f);`。在它后面、创建相机的注释前面加下面两行。

    // 取出父类为当前角色创建的骨骼网格组件。无入参，返回已有组件的指针。
    USkeletalMeshComponent* MeshComp = GetMesh();

    // 设置网格相对胶囊体的旋转。依次传入俯仰 0°、偏航 −90°、翻滚 0°。无返回值。
    MeshComp->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));

写完后，构造函数里的顺序应该是这样。原来的代码都保留。

    ① 指定移动组件的类型                  第 17 课
    ② 取出胶囊体，设置尺寸                第 18 课
    ③ 取出骨骼网格组件，设置相对旋转       今天加在这里
    ④ 创建相机，设置相对位置              第 17 课

## 2. 为什么又是 Get？我还没给角色选模型啊

把这两行放在一起看。

    // 上一课，取出胶囊体，后面用它设置碰撞尺寸。
    UCapsuleComponent* CapsuleComp = GetCapsuleComponent();

    // 这一课，取出骨骼网格组件，后面用它设置模型朝向。
    USkeletalMeshComponent* MeshComp = GetMesh();

两次都是取父类已有的组件。打开 UE 的 [Character.cpp 第 118 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L118)，父类默认创建 `Mesh`。接着在[第 128 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Character.cpp#L128)，它把 `Mesh` 挂到胶囊体下面。

    当前角色
    └── CapsuleComponent   胶囊体，上一课设置了尺寸
        └── Mesh           骨骼网格组件，今天设置朝向
            └── 模型资产    可以稍后再指定

[GetMesh() 第 390 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/GameFramework/Character.h#L390)直接返回 `Mesh`。你起的局部变量名 `MeshComp` 指向这个组件。**即使还没选人物模型，组件也可以先有自己的朝向。** 今天这两行不会加载人物模型。

## 3. 为什么 −90 写在中间？

第 17 课你给相机写过 `FVector(-300.0f, 0.0f, 75.0f)`。那三个数按 `X、Y、Z` 表示位置。今天用的 `FRotator` 按 [UE 构造函数的参数顺序](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Public/Math/Rotator.h#L103)表示三个角度。

    FRotator( 0.0f,  -90.0f,  0.0f )
               ↓        ↓       ↓
             Pitch     Yaw     Roll
              抬头     转向     侧倾

| 参数 | 绕哪根轴转 | 这次传的值 |
| --- | --- | --- |
| `Pitch` 俯仰 | 右方轴 Y | `0°`，不抬头或低头 |
| `Yaw` 偏航 | 上方轴 Z | `-90°`，从右方转向前方 |
| `Roll` 翻滚 | 前方轴 X | `0°`，不向两侧倾斜 |

`SetRelativeRotation` 的 `Relative` 指相对于挂接的父组件。这里父组件是胶囊体。它把网格的相对偏航角**设为 −90°**，重复设置同一个值也不会越转越多。

这个角度由原版 Lyra 模型的导出朝向决定。如果模型本来就朝 +X，相同的偏移会让它朝左。以后换模型时，先看模型的正面朝哪边。

<details>
<summary>对照原版 Lyra 和 S01，为什么只取这两行？</summary>

- [原版 Lyra 第 10 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L10)引入头文件。[第 44～47 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L44)依次取组件、检查指针、设置旋转、设置碰撞预设。今天只取其中的第 44、46 行，和 [S01 第 30～31 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L30)一致。碰撞预设与上一课的胶囊体配置一起留到后面。
- [UE 的 SetRelativeRotation 声明](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Components/SceneComponent.h#L429)接收 `NewRotation`。本例只传这个参数，其余沿用默认值，`bSweep=false`、`OutSweepHitResult=nullptr`、`Teleport=ETeleportType::None`。本次没有接收碰撞结果。
- [UE 的 Rotator.h 第 45～52 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Public/Math/Rotator.h#L45)给出了各轴的正负方向。`Yaw` 正值向右，负值向左。

</details>

**保存 `LyraCharacter.cpp` 就完成了。** 这次只写构造函数，不用打开蓝图或编译。

[下一课 · 已经有移动组件了，为什么还要 CastChecked？](20_已经有移动组件为什么还要CastChecked_LyraCharacter.cpp.md)
