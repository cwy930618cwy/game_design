# LyraCharacter.h · 角色的公共入口

[S01 操作首页](../../../00_从蓝图新建角色.md)

[第 16 课 · 角色为什么要声明相机，却不用再声明移动组件？](../../../从零开始/16_角色为什么只声明相机不用再声明移动组件_LyraCharacter.h.md)

[第 25 课 · 同一个按键怎么切换蹲下和起身？](../../../从零开始/25_同一个按键怎么切换蹲下和起身_ToggleCrouch.md)

[第 26 课 · 移动组件允许跳跃，为什么蹲着还跳不了？](../../../从零开始/26_移动组件允许跳跃为什么蹲着还跳不了_CanJumpInternal_Implementation.md)

[第 33 课 · 怎么把 PawnExtensionComponent 装到角色上？](../../../从零开始/33_怎么把PawnExtensionComponent装到角色上_LyraCharacter.md)

项目文件为 [Source/LyraGame/Character/LyraCharacter.h](../../../../../../../Source/LyraGame/Character/LyraCharacter.h)。Lyra 对照路径为 `Source/LyraGame/Character/LyraCharacter.h`。

## 它在角色中负责什么

ALyraCharacter 是创建角色蓝图可选的原生父类，继承 AModularCharacter。它组装通用组件，玩家输入交给英雄组件。

## 数据从哪里来

构造函数的 ObjectInitializer 由 UE 传入。PawnExtComponent 和 CameraComponent 指向构造时创建的对象。PossessedBy 的 NewController 是接管者，SetupPlayerInputComponent 的参数由引擎提供。

## 从这里接着看

先看两个成员，再看构造函数。想直接看到模型并操作角色，从 B_Hero_Default 创建子蓝图。

[ModularCharacter.h](../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h.md) · [LyraCharacter.cpp](LyraCharacter.cpp.md) · [LyraPawnExtensionComponent.h](LyraPawnExtensionComponent.h.md) · [B_Hero_Default.uasset](../../../Content/Characters/Heroes/B_Hero_Default.uasset.md)

