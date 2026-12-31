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
