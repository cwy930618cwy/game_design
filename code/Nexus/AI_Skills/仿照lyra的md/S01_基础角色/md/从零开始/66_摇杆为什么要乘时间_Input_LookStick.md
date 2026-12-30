# 第 66 课 · 同样是转视角，摇杆为什么乘帧时长？

[上一课 · 65](./65_鼠标怎么转视角_Input_LookMouse.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 67](./67_把三个动作接到函数_BindNativeAction.md)

**打开手写文件**　`Character/LyraHeroComponent.h` · `Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

假设手柄右摇杆一直推到最右，输入值持续是 `(1,0)`。如果每一帧都直接加固定转角，帧数越多，一秒内就转得越多。**把速度换成本帧的转角，才知道这次该提交多少。**

## 1. 在 .h 的 Input_LookMouse 下面加声明

```cpp
// 读取摇杆的方向和幅度，按时间换算转角。
void Input_LookStick(const FInputActionValue& InputActionValue);
```

## 2. 在 .cpp 顶部准备时间和速度

包含区增加这一行。

```cpp
// 引入世界对象的定义，用它查询本帧经过的秒数。
#include "Engine/World.h"
```

在所有 `#include` 之后、`NAME_ActorFeatureName` 的定义之前加这一段。`LyraHero` 是命名空间，`::` 后面取这个命名空间里的常量。两个数字来自[原版第 31～35 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L31)。

```cpp
// 摇杆满幅时每秒的旋转角度，沿用 Lyra 的默认值。
namespace LyraHero
{
    // 水平方向的旋转速度。
    static constexpr float LookYawRate = 300.0f;
    // 垂直方向的旋转速度。
    static constexpr float LookPitchRate = 165.0f;
}
```

## 3. 在 .cpp 的 Input_LookMouse 之后写回调

```cpp
// 摇杆读数表示持续的方向和力度，乘以帧时长得到本帧转角。
void ULyraHeroComponent::Input_LookStick(const FInputActionValue& InputActionValue)
{
    // 获取输入所控制的角色。
    APawn* Pawn = GetPawnChecked<APawn>();
    // 读取摇杆两轴的输入幅度。
    const FVector2D Value = InputActionValue.Get<FVector2D>();
    // 当前世界距离上一帧经过的秒数。
    const float DeltaSeconds = GetWorld()->GetDeltaSeconds();
    Pawn->AddControllerYawInput(Value.X * LyraHero::LookYawRate * DeltaSeconds);
    Pawn->AddControllerPitchInput(Value.Y * LyraHero::LookPitchRate * DeltaSeconds);
}
```

`InputActionValue` 由增强输入传来。`GetWorld()->GetDeltaSeconds()` 无显式参数，返回当前世界这一帧的秒数。回调无出参、无返回值。

| 水平推力 | 每帧秒数 | 本帧传给 Yaw 的量 | 持续一秒的输入总量 |
| --- | --- | --- | --- |
| 满推 1 | 1/60 | 1 × 300 × 1/60 = 5 | 300 |
| 满推 1 | 1/30 | 1 × 300 × 1/30 = 10 | 300 |
| 半推 0.5 | 1/60 | 0.5 × 300 × 1/60 = 2.5 | 150 |

表格暂时忽略死区、后续缩放和视角限制。上下转动时换用 `Value.Y` 和 `165`。到这里三个回调都定义了。光写完这些方法，UE 还不知道触发哪个动作时该调用它们。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 204 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L204) · [Lyra 原版第 426 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L426) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 67　动作和三个回调到底在哪一行连上？](./67_把三个动作接到函数_BindNativeAction.md)
