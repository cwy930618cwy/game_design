# Nexus.uproject · UE 打开的工程描述

[S01 操作首页](00_从蓝图新建角色.md)

项目文件为 [Nexus.uproject](../../../../Nexus.uproject)。Lyra 对照路径为 `LyraStarterGame.uproject`。

## 它在角色中负责什么

Nexus 是工程名。Modules 沿用 LyraGame 与 LyraEditor，分别用于游戏运行和编辑器。

## 数据从哪里来

EngineAssociation 为 5.6。Plugins 启用 ModularGameplay、ModularGameplayActors、CommonGame、GameFeatures 和 EnhancedInput 等依赖。

## 从这里接着看

打开 Nexus.uproject。手动编译时选 LyraEditor，模块更名后请使用更新过的工程文件。

[LyraGame.Target.cs](Source/LyraGame.Target.cs.md) · [LyraEditor.Target.cs](Source/LyraEditor.Target.cs.md) · [ModularGameplayActors.uplugin](Plugins/ModularGameplayActors/ModularGameplayActors.uplugin.md) · [CommonGame.uplugin](Plugins/CommonGame/CommonGame.uplugin.md)

