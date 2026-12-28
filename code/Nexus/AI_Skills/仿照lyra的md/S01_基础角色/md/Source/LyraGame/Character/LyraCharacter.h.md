# LyraCharacter.h · 角色的公共入口

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/Character/LyraCharacter.h](../../../../../../../Source/LyraGame/Character/LyraCharacter.h)。Lyra 对照路径为 `Source/LyraGame/Character/LyraCharacter.h`。

## 它在角色中负责什么

ALyraCharacter 是创建角色蓝图可选的原生父类，继承 AModularCharacter。它组装通用组件，玩家输入交给英雄组件。

## 数据从哪里来

构造函数的 ObjectInitializer 由 UE 传入。PawnExtComponent 和 CameraComponent 指向构造时创建的对象。PossessedBy 的 NewController 是接管者，SetupPlayerInputComponent 的参数由引擎提供。

## 从这里接着看

先看两个成员，再看构造函数。想直接看到模型并操作角色，从 B_Hero_Default 创建子蓝图。

[ModularCharacter.h](../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h.md) · [LyraCharacter.cpp](LyraCharacter.cpp.md) · [LyraPawnExtensionComponent.h](LyraPawnExtensionComponent.h.md) · [B_Hero_Default.uasset](../../../Content/Characters/Heroes/B_Hero_Default.uasset.md)

