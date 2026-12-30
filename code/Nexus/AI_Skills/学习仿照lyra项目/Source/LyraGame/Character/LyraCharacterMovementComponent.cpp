// 版权归 Epic Games 所有，保留所有权利。

// 引入第 12 课的类声明。
#include "LyraCharacterMovementComponent.h"

// 角色检查跳跃条件时调用。无入参、无出参。
// 返回 true 表示移动状态允许继续检查，false 表示这次不能跳。
bool ULyraCharacterMovementComponent::CanAttemptJump() const
{
    // 组件允许跳跃，并且角色处于地面移动模式或普通跳跃的空中模式。
    return IsJumpAllowed() && (IsMovingOnGround() || IsFalling());
}