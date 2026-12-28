# LyraCharacterMovementComponent.cpp · 移动组件怎样判断跳跃

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/Character/LyraCharacterMovementComponent.cpp](../../../../../../../Source/LyraGame/Character/LyraCharacterMovementComponent.cpp)。Lyra 对照路径为 `Source/LyraGame/Character/LyraCharacterMovementComponent.cpp`。

## 它在角色中负责什么

引擎准备处理一次跳跃请求时检查移动状态，角色再检查次数等限制。

## 数据从哪里来

IsJumpAllowed 负责移动能力判断。IsMovingOnGround 和 IsFalling 任一为真时允许继续检查。

## 从这里接着看

此处保留 Lyra 的判断。S01 尚未接入跳跃技能，按空格没有配置对应技能。

[LyraCharacterMovementComponent.h](LyraCharacterMovementComponent.h.md) · [LyraCharacter.cpp](LyraCharacter.cpp.md)

