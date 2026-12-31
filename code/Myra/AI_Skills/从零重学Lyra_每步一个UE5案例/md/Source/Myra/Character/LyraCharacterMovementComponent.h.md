# Source/Myra/Character/LyraCharacterMovementComponent.h

<!-- S01-STEP-CODE -->

[第 09 课](#s09)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s09"></a>

## 第 09 课 · 移动组件和胶囊碰撞

[回到本课](../../../课堂记录/S01_从空白到角色移动/09_移动组件和胶囊碰撞.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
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
~~~
