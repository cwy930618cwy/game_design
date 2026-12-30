# 第 21 课 · 松开 W 后，角色怎么停下来？

[上一课 · 取回移动组件](20_已经有移动组件为什么还要CastChecked_LyraCharacter.cpp.md) · [学习目录](../../../00_学习目录.md) · [完整 S01 文件速查](../Source/LyraGame/Character/LyraCharacter.cpp.md)

想象你控制原版 Lyra 的射击英雄，在平地上按住 W 往前跑。现在做两次不同的操作。

    第一次    松开 W，立刻按 D     → 还在移动，速度方向逐渐向右
    第二次    松开 W，什么都不按   → 开始减速，最后停下

今天看同一个移动组件怎样处理这两件事。先记住一个关键点，**地面摩擦会影响换向，松键后用哪一个摩擦值还要看一个开关。**

## 1. 继续写 LyraCharacter.cpp，只加四行

在 Rider 按 `Ctrl+P`，打开[手写项目的 LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L37)。第 37 行已经取到了 `LyraMoveComp`，今天继续用它。

找到[第 43 行](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp#L43)的 `LyraMoveComp->MaxAcceleration = 2400.0f;`。在它下方、创建相机的注释之前，按原版 [LyraCharacter.cpp 第 52～55 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L52)的顺序加下面四行。

    // 制动时，把选中的摩擦值乘以这个倍率。1 表示保持原值。
    LyraMoveComp->BrakingFrictionFactor = 1.0f;

    // 单独的制动摩擦值。只有开启独立制动摩擦时才会选用它。
    LyraMoveComp->BrakingFriction = 6.0f;

    // 地面摩擦，影响移动方向改变的快慢。默认也用于地面制动。
    LyraMoveComp->GroundFriction = 8.0f;

    // 地面制动时，沿当前速度的反方向施加恒定减速度，单位为厘米/秒²。
    LyraMoveComp->BrakingDecelerationWalking = 1400.0f;

**写完这四行就停。** 不用改昨天的 `2400.0f`，也不用手写松开 W 的事件。你在构造函数里设置参数，移动组件在角色行走时读取它们。

## 2. 从 W 换到 D，为什么会用到地面摩擦？

原版 [IMC_Default](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Content/Input/Mappings/IMC_Default.uasset) 把 W、A、S、D 配给 `IA_Move`。[LyraHeroComponent.cpp 第 393、399 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L393)把向右和向前的输入交给角色。

从往前跑改成向右跑时，角色还有向前的速度。UE 会根据新的输入方向调整速度。看[地面行走代码第 5584 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L5584)，第二个参数就是你刚写的 `GroundFriction`。

    // UE 计算这一步的行走速度，传入时间步长、地面摩擦、是否为流体、制动减速度。
    CalcVelocity(timeTick, GroundFriction, false, GetMaxBrakingDeceleration());

    原来的速度方向  ↑       换方向的过程中  ↗       新输入方向  →

在普通行走、没有超速的情况下，[CalcVelocity 第 3819～3824 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3819)会用摩擦值调整速度方向。其他条件相同时，地面摩擦越大，越快转向新的移动方向。这里说的是**往哪儿移动**，角色的脸朝哪里留到下一课。

## 3. 松开 W 后，到底用 6 还是 8？

上一段里，`GroundFriction` 传进 `CalcVelocity` 后，在函数内部叫 `Friction`。没有其他移动输入或路径请求时，角色进入制动分支。打开 [UE 第 3810 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L3810)，只看这一个选择。

    // 开关为真时选独立制动摩擦，否则沿用当前移动模式传进来的摩擦。
    const float ActualBrakingFriction = (bUseSeparateBrakingFriction ? BrakingFriction : Friction);

把它换成今天写的数值。

    bUseSeparateBrakingFriction    是否单独设置制动摩擦？
       ├── false  →  选 GroundFriction  = 8
       └── true   →  选 BrakingFriction = 6    （假设保留构造函数里的 6）
                         ↓
             选中的值 × BrakingFrictionFactor

UE 5.6 在[移动组件构造函数第 780 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L780)把开关设为 `false`。你的手写代码沿用这个默认值，所以**按当前 C++ 配置，普通地面制动用的是 8 × 1 = 8**。即使只把 `6` 改成别的数字，这条分支依然选 `8`。

那 `1400` 又用在哪？[GetMaxBrakingDeceleration() 第 4251～4253 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L4251)在行走时返回 `BrakingDecelerationWalking`。UE 减速时会同时算两部分。

| 哪一部分 | 角色跑得很快时 | 角色快停下时 |
| --- | --- | --- |
| 摩擦带来的减速 | 速度越大，作用越强 | 随速度减小而减弱 |
| `BrakingDecelerationWalking` | 沿速度反方向减速 | 仍按设定的恒定减速度帮助收尾，直到停下 |

这就是为什么不能把 `8` 和 `1400` 直接相加。感兴趣再读 [ApplyVelocityBraking 第 4280～4307 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L4280)，先乘摩擦倍率，再结合当前速度和恒定减速度更新速度。

## 4. 原版射击英雄为什么又是另一个数？

在你本机的 Lyra 5.6 里，[B_Hero_ShooterMannequin](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Game/B_Hero_ShooterMannequin.uasset) 给移动组件 `CharMoveComp` 保存了自己的设置。把它和 [ALyraCharacter 构造函数](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L49)分开看。

| 设置 | 手写角色按本课写完后的 C++ 默认值 | 原版射击英雄蓝图的配置 |
| --- | ---: | ---: |
| `MaxAcceleration` 最大加速度 | 2400 | 1200 |
| `bUseSeparateBrakingFriction` 独立制动摩擦 | 关 | 开 |
| `BrakingFriction` 独立制动摩擦值 | 6 | 3 |
| 普通地面制动选中的摩擦值 | **8**，取地面摩擦 | **3**，取蓝图配置的独立制动摩擦 |

两列都按初始配置说明，不考虑运行中技能或其他逻辑再修改参数。**你正在写可复用的角色基类，所以保留原版 C++ 的值。** 射击英雄可以在自己的蓝图里单独调整，其他角色仍能沿用基类默认值。

想看原版具体填在哪，可以在 Lyra 工程的内容浏览器搜索 `B_Hero_ShooterMannequin`，打开后选中左侧的 **Character Movement** 组件，在详情里依次搜 `Use Separate Braking Friction`、`Braking Friction` 和 `Max Acceleration`。只看即可，无需改动蓝图。

**本课进度**　保存 `LyraCharacter.cpp`。今天的四行对应 [S01 第 38～41 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L38)，不需要编译。

[下一课 · 按 D 向右移动时，角色为什么还能朝前？](22_按D向右移动时角色为什么还能朝前_LyraCharacter.cpp.md)
