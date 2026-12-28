# LyraEditor.Target.cs · 编辑器构建目标

[第 02 课 · 手写编辑器目标](../从零开始/02_编辑器为什么也要编译游戏代码_LyraEditor.Target.cs.md) · [S01 操作首页](../00_从蓝图新建角色.md)

项目文件为 [Source/LyraEditor.Target.cs](../../../../../Source/LyraEditor.Target.cs)。Lyra 对照路径为 `Source/LyraEditor.Target.cs`。

## 它在角色中负责什么

打开或编译编辑器工程时使用 LyraEditorTarget，同时包含运行模块和编辑器扩展。

## 数据从哪里来

TargetInfo 提供目标信息。Type 取 Editor，ExtraModuleNames 同时列出 LyraGame 和 LyraEditor。构造函数没有返回值。

## 从这里接着看

在 IDE 里选择 LyraEditor、Win64、Development Editor。工程文件仍叫 Nexus.uproject。

[LyraGame.Target.cs](LyraGame.Target.cs.md) · [LyraEditor.Build.cs](LyraEditor/LyraEditor.Build.cs.md)

