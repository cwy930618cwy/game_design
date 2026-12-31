#pragma once
#include "GameFramework/CharacterMovementComponent.h"
#include "LyraCharacterMovementComponent.generated.h"

// 替换 ACharacter 已有的移动组件，保留引擎的移动计算。
UCLASS()
class MYRA_API ULyraCharacterMovementComponent : public UCharacterMovementComponent
{
    GENERATED_BODY()
public:
    // 父类创建默认子对象时传入初始化信息。
    ULyraCharacterMovementComponent(const FObjectInitializer& ObjectInitializer);
    // 角色询问能否尝试跳跃时，返回当前移动模式是否允许尝试。
    virtual bool CanAttemptJump() const override;
};
