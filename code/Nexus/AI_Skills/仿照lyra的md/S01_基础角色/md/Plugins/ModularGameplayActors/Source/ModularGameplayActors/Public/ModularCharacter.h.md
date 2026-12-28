# ModularCharacter.h · 支持扩展的角色父类

[S01 操作首页](../../../../../00_从蓝图新建角色.md)

项目文件为 [Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h)。Lyra 对照路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h`。

## 它在角色中负责什么

AModularCharacter 继承 ACharacter，是 ALyraCharacter 的直接父类。

## 数据从哪里来

PreInitializeComponents、BeginPlay 均由引擎调用。EndPlay 接收离场原因，三个方法都没有返回值。

## 从这里接着看

在父类链上向上看一层，胶囊体、骨骼网格和移动组件来自 ACharacter。

[ModularCharacter.cpp](../Private/ModularCharacter.cpp.md) · [LyraCharacter.h](../../../../../Source/LyraGame/Character/LyraCharacter.h.md)

