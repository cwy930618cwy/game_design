# ModularGameplayActors.uplugin · 启用可扩展角色插件

[S01 操作首页](../../00_从蓝图新建角色.md)

项目文件为 [Plugins/ModularGameplayActors/ModularGameplayActors.uplugin](../../../../../../Plugins/ModularGameplayActors/ModularGameplayActors.uplugin)。Lyra 对照路径为 `Plugins/ModularGameplayActors/ModularGameplayActors.uplugin`。

## 它在角色中负责什么

描述 ModularGameplayActors 的运行模块及其对引擎 ModularGameplay 的依赖。

## 数据从哪里来

Modules 指定模块名、运行时类型和加载阶段。Plugins 指定需要一起启用的插件。

## 从这里接着看

先看插件描述，再看 Public/ModularCharacter.h 如何让角色接收扩展。

[ModularGameplayActors.Build.cs](Source/ModularGameplayActors/ModularGameplayActors.Build.cs.md) · [ModularCharacter.h](Source/ModularGameplayActors/Public/ModularCharacter.h.md)

