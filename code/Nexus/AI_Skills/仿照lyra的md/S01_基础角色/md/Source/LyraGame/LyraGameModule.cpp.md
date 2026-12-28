# LyraGameModule.cpp · 注册游戏主模块

[S01 操作首页](../../00_从蓝图新建角色.md)

项目文件为 [Source/LyraGame/LyraGameModule.cpp](../../../../../../Source/LyraGame/LyraGameModule.cpp)。Lyra 对照路径为 `Source/LyraGame/LyraGameModule.cpp`。

## 它在角色中负责什么

UE 按工程描述中的模块名载入 FLyraGameModule。

## 数据从哪里来

IMPLEMENT_PRIMARY_GAME_MODULE 的三个参数分别是实现类型、模块标识和游戏模块名称。这里登记的是 LyraGame。

## 从这里接着看

观察蓝图父类的完整路径，原生角色属于 /Script/LyraGame。

[LyraGame.Target.cs](../LyraGame.Target.cs.md) · [LyraGame.Build.cs](LyraGame.Build.cs.md) · [LyraCharacter.h](Character/LyraCharacter.h.md)

