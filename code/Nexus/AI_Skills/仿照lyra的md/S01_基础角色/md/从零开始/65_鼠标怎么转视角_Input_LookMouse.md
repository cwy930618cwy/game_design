# 第 65 课 · 鼠标移动量怎么传给控制器？

[上一课 · 64](./64_按W往哪里走_Input_Move.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 66](./66_摇杆为什么要乘时间_Input_LookStick.md)

**打开手写文件**　`Character/LyraHeroComponent.h` · `Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

第 64 课从控制器读取水平角。那你左右移动鼠标时，谁把转向输入交给控制器？这次看 `Input_LookMouse`。

## 1. 接着写第二个回调

在 `LyraHeroComponent.h` 的 `protected:` 里，紧跟 `Input_Move` 声明加一行。

```cpp
// 读取鼠标每帧的水平和垂直增量，更新控制器朝向。
void Input_LookMouse(const FInputActionValue& InputActionValue);
```

在 `LyraHeroComponent.cpp` 的 `Input_Move` 函数结束后追加。

```cpp
// 鼠标已经提供本帧的移动增量，直接传给控制器。
void ULyraHeroComponent::Input_LookMouse(const FInputActionValue& InputActionValue)
{
    // 获取输入所控制的角色。
    APawn* Pawn = GetPawnChecked<APawn>();
    // 水平分量控制转身，垂直分量控制视角俯仰。
    const FVector2D Value = InputActionValue.Get<FVector2D>();
    Pawn->AddControllerYawInput(Value.X);
    Pawn->AddControllerPitchInput(Value.Y);
}
```

## 2. 拿一次鼠标移动代进去

假设 `IA_MouseLook` 经映射修饰后交给回调 `(3, -1)`。`InputActionValue` 是增强输入传来的只读值。方法无出参、无返回值。

```text
Value.X =  3 → Pawn->AddControllerYawInput(3)    → 左右转向输入
Value.Y = -1 → Pawn->AddControllerPitchInput(-1) → 上下俯仰输入
```

这两个方法各接收一个数，无返回值。引擎在 [Pawn.cpp 第 858～875 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Pawn.cpp#L858)把它交给本地玩家控制器。`3` 是输入量，后面可能经过缩放、限制等处理，不能直接断言屏幕一定转过三度。

## 3. 为什么这里没有直接操作相机

- 角色在[构造函数](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L56)用 `bUseControllerRotationYaw = true` 跟随水平朝向，`bUseControllerRotationPitch = false` 让身体保持直立。
- 在 [Character_Default 的说明](../Content/Characters/Character_Default.uasset.md)里可以看到相机的设置。在编辑器选中 CameraComponent，查找 `Use Pawn Control Rotation`，看相机如何使用控制朝向。

鼠标动作传来的通常是本次移动增量，所以这里直接提交两个分量。摇杆推住不动时却会持续给出幅度，下一课看同一个数为何要再乘时间。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 193 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L193) · [Lyra 原版第 404 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L404) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 66　同样是转视角，摇杆为什么乘帧时长？](./66_摇杆为什么要乘时间_Input_LookStick.md)
