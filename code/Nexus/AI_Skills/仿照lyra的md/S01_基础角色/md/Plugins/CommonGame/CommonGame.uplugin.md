# CommonGame.uplugin · 通用游戏插件描述

[S01 操作首页](../../00_从蓝图新建角色.md)

项目文件为 [Plugins/CommonGame/CommonGame.uplugin](../../../../../../Plugins/CommonGame/CommonGame.uplugin)。Lyra 对照路径为 `Plugins/CommonGame/CommonGame.uplugin`。

## 它在角色中负责什么

为游戏实例提供 CommonGame 运行模块。S01 只接入本阶段需要的基类。

## 数据从哪里来

Modules 中的 Name 必须对上 CommonGame.Build.cs。CanContainContent 为假，角色模型保存在项目内容目录。

## 从这里接着看

对照 ULyraGameInstance 的父类，确认它来自 CommonGame 插件。

[CommonGame.Build.cs](Source/CommonGame.Build.cs.md) · [CommonGameInstance.h](Source/Public/CommonGameInstance.h.md) · [LyraGameInstance.h](../../Source/LyraGame/System/LyraGameInstance.h.md)

