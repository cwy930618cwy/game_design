# 第 64 课 · 按 W 后，朝哪个方向走？

[上一课 · 63](./63_把按键映射交给本地玩家_AddMappingContext.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 65](./65_鼠标怎么转视角_Input_LookMouse.md)

**打开手写文件**　`Character/LyraHeroComponent.h` · `Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

**先假设增强输入已经把 W 算成了二维值 `(0, 1)`。** 这一课只回答，人物应该沿世界里的哪个方向走。第 67 课再把动作接到方法。

## 1. 在 Hero 头文件 protected 声明回调

放在 `InitializePlayerInput` 之后。参数由增强输入在动作触发时传入，是当前动作值的只读引用，无出参、无返回值。

```cpp
// 读取动作值的左右和前后分量，沿控制器的水平方向移动。
void Input_Move(const FInputActionValue& InputActionValue);
```

## 2. 在 .cpp 最下面新增一个独立方法

先找到整个 `InitializePlayerInput` 的结束大括号。下面的函数和它平级。

```cpp
// 将二维动作转换为水平移动方向，抬头或低头不改变移动速度。
void ULyraHeroComponent::Input_Move(const FInputActionValue& InputActionValue)
{
    // 使用此组件所属的角色。
    APawn* Pawn = GetPawnChecked<APawn>();
    // 角色的控制器提供水平方向。
    if (AController* Controller = Pawn->GetController())
    {
        // X 表示左右，Y 表示前后。
        const FVector2D Value = InputActionValue.Get<FVector2D>();
        // 只取偏航角，忽略俯仰和翻滚。
        const FRotator MovementRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        Pawn->AddMovementInput(MovementRotation.RotateVector(FVector::RightVector), Value.X);
        Pawn->AddMovementInput(MovementRotation.RotateVector(FVector::ForwardVector), Value.Y);
    }
}
```

## 3. 顺着 W 走一次

1. `GetPawnChecked` 得到这个 Hero 所属的角色。`GetController()` 取得控制器，取不到就跳过本次移动。
2. `Get<FVector2D>()` 把输入读成两个数。`Value.X` 是向右的分量，`Value.Y` 是向前的分量。
3. `GetControlRotation().Yaw` 取控制器朝向的水平角。`FRotator(0, Yaw, 0)` 把俯仰和翻滚去掉，抬头时仍然沿地面方向算。
4. `RotateVector` 把标准右向、前向转到当前朝向。`AddMovementInput` 接收世界方向和力度，第三个可选参数 `bForce` 默认是假，无返回值。

| 给回调的值 | 右向力度 X | 前向力度 Y | 水平朝向为 0° 时 |
| --- | --- | --- | --- |
| W 举例 `(0,1)` | 0 | 1 | 沿世界 +X |
| D 举例 `(1,0)` | 1 | 0 | 沿世界 +Y |
| S 举例 `(0,-1)` | 0 | -1 | 沿世界 −X |

**输入的 X 和世界坐标的 X 是两套含义。** 如果控制器已经向右转了 90°，同一个 W 会沿世界 +Y 方向走。二维值来自 IMC 处理后的动作，本函数没有读取键盘字母。

[UE 的 AddMovementInput](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L803) 把输入交给移动逻辑。[移动组件更新时读取积累的输入](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Components/CharacterMovementComponent.cpp#L1610)，所以角色不需要自己每帧改坐标。原版还会在手动移动时取消自动奔跑，S01 没有加入那套功能。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 176 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L176) · [Lyra 原版第 374 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L374) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 65　鼠标移动量怎么传给控制器？](./65_鼠标怎么转视角_Input_LookMouse.md)
