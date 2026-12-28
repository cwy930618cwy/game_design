# LyraEditor.cpp · 注册编辑器扩展模块

[S01 操作首页](../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraEditor/LyraEditor.cpp](../../../../../../Source/LyraEditor/LyraEditor.cpp)。Lyra 对照路径为 `Source/LyraEditor/LyraEditor.cpp`。

## 它在角色中负责什么

编辑器启动时加载 FLyraEditorModule，游戏角色不依赖这个模块。

## 数据从哪里来

IMPLEMENT_MODULE 接受模块实现类和模块名，向模块管理器登记 LyraEditor。

## 从这里接着看

S01 仅保留模块入口，角色组装请看 LyraCharacter.cpp。

[LyraEditor.Target.cs](../LyraEditor.Target.cs.md) · [LyraEditor.Build.cs](LyraEditor.Build.cs.md) · [LyraCharacter.cpp](../LyraGame/Character/LyraCharacter.cpp.md)

