# LyraCharacterMovementComponent.h · 角色移动组件的声明

[S01 操作首页](../../../00_从蓝图新建角色.md)

[原版 Lyra 使用例子 · 蹲着按跳跃，谁调用了 CanAttemptJump？](LyraCharacterMovementComponent_原版使用例子_蹲着按跳跃.md)

项目文件为 [Source/LyraGame/Character/LyraCharacterMovementComponent.h](../../../../../../../Source/LyraGame/Character/LyraCharacterMovementComponent.h)。Lyra 对照路径为 `Source/LyraGame/Character/LyraCharacterMovementComponent.h`。

## 它在角色中负责什么

继承 UCharacterMovementComponent，沿用引擎的移动模拟。

## 数据从哪里来

CanAttemptJump 没有入参，返回能否尝试跳跃。这个方法不会主动触发跳跃。

## 从这里接着看

打开角色蓝图的移动组件，查看实际类型。它替换了默认类型，组件树中只需要一个。

[LyraCharacterMovementComponent.cpp](LyraCharacterMovementComponent.cpp.md) · [LyraCharacter.cpp](LyraCharacter.cpp.md)

