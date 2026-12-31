# Source/Myra/Character/LyraCharacterMovementComponent.cpp

<!-- S01-STEP-CODE -->

[第 09 课](#s09)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s09"></a>

## 第 09 课 · 移动组件和胶囊碰撞

[回到本课](../../../课堂记录/S01_从空白到角色移动/09_移动组件和胶囊碰撞.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#include "LyraCharacterMovementComponent.h"

// 设置本组用来做对照的默认上限，单位为厘米每秒。
ULyraCharacterMovementComponent::ULyraCharacterMovementComponent(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    MaxWalkSpeed = 600.0f;
}

// 沿用 Lyra 允许在地面或下落时尝试的规则，跳跃次数仍由角色判断。
bool ULyraCharacterMovementComponent::CanAttemptJump() const
{
    return IsJumpAllowed() && (IsMovingOnGround() || IsFalling());
}
~~~
