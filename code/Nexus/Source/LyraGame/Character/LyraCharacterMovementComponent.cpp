// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraCharacterMovementComponent.h"

// 沿用 Lyra 的移动判断，省去蹲伏限制。空中能否再跳由角色检查。
bool ULyraCharacterMovementComponent::CanAttemptJump() const
{
	return IsJumpAllowed() && (IsMovingOnGround() || IsFalling());
}
