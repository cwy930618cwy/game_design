# LyraEditor.Build.cs · 编辑器模块的依赖

[S01 操作首页](../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraEditor/LyraEditor.Build.cs](../../../../../../Source/LyraEditor/LyraEditor.Build.cs)。Lyra 对照路径为 `Source/LyraEditor/LyraEditor.Build.cs`。

## 它在角色中负责什么

只给 LyraEditor 指定依赖，打包游戏时不需要这个模块。

## 数据从哪里来

构建工具把 Target 传给构造函数。LyraGame 提供角色类型，编辑器接口来自 UnrealEd。

## 从这里接着看

对照运行模块的依赖表，确认编辑器依赖没有进入角色模块。

[LyraEditor.Target.cs](../LyraEditor.Target.cs.md) · [LyraEditor.cpp](LyraEditor.cpp.md) · [LyraGame.Build.cs](../LyraGame/LyraGame.Build.cs.md)

