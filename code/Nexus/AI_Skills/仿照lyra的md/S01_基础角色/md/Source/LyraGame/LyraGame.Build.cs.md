# LyraGame.Build.cs · 角色运行模块的依赖

[第 03 课 · 手写游戏模块的构建规则](../../从零开始/03_编译游戏模块还需要哪些代码_LyraGame.Build.cs.md) · [S01 操作首页](../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/LyraGame.Build.cs](../../../../../../Source/LyraGame/LyraGame.Build.cs)。Lyra 对照路径为 `Source/LyraGame/LyraGame.Build.cs`。

## 它在角色中负责什么

编译 LyraGame 前，构建工具读取这里。其他源码能否引用插件提供的父类由此决定。

## 数据从哪里来

ReadOnlyTargetRules 提供目标环境。PublicDependencyModuleNames 公开角色头文件使用的模块，私有依赖供实现文件内部使用。

## 从这里接着看

从 ModularGameplayActors 这项往下追，就能找到 AModularCharacter 的头文件。

[ModularGameplayActors.uplugin](../../Plugins/ModularGameplayActors/ModularGameplayActors.uplugin.md) · [ModularCharacter.h](../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h.md) · [LyraCharacter.h](Character/LyraCharacter.h.md)

