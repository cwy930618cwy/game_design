// 版权归 Epic Games 所有，保留所有权利。

// 避免在同一个编译单元里重复包含这个头文件。
#pragma once

// 引入 UE 自带的角色移动组件，作为下面这个类的父类。
#include "GameFramework/CharacterMovementComponent.h"

// 由 UE 的头文件工具自动生成，放在本文件所有 #include 的最后。
#include "LyraCharacterMovementComponent.generated.h"

// 沿用 UE 的移动模拟，让 Lyra 可以单独调整跳跃条件。
UCLASS(MinimalAPI, Config=Game)
class ULyraCharacterMovementComponent : public UCharacterMovementComponent
{
    // 接入 UE 为这个类生成的代码。
    GENERATED_BODY()

public:
    // 角色检查跳跃条件时调用。无入参、无出参。
    // 返回 true 表示移动状态允许继续检查，false 表示这次不能跳。
    LYRAGAME_API virtual bool CanAttemptJump() const override;
};