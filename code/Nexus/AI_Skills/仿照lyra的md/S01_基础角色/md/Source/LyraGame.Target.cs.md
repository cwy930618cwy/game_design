# LyraGame.Target.cs · 游戏构建目标

[第 01 课 · 逐行讲解](../从零开始/01_游戏要编译什么_LyraGame.Target.cs.md) · [S01 操作首页](../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame.Target.cs](../../../../../Source/LyraGame.Target.cs)。Lyra 对照路径为 `Source/LyraGame.Target.cs`。

## 它在角色中负责什么

构建游戏时由 UnrealBuildTool 创建 LyraGameTarget。它把 LyraGame 放进要编译的模块列表。

## 数据从哪里来

TargetInfo 由构建命令提供平台和配置。ApplySharedLyraTargetSettings 修改传入的 Target，统一 V5 构建规则和 UE 5.6 头文件顺序。

## 从这里接着看

在编辑器目标里找到同一个方法调用，两个目标共用设置。

[LyraEditor.Target.cs](LyraEditor.Target.cs.md) · [LyraGame.Build.cs](LyraGame/LyraGame.Build.cs.md)

