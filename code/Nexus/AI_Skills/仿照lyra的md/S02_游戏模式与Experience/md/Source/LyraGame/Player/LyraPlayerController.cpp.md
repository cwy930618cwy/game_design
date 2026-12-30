# LyraPlayerController.cpp · 控制器怎样返回玩家状态

[S02 目录](../../../00_从体验到角色出生.md) · [第 03 课 · 控制器和被控制的角色，能分开看吗？](../../../从零开始/03_输入归谁管_LyraPlayerController.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/Player/LyraPlayerController.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Player/LyraPlayerController.cpp#L144)

相对路径为 `Source/LyraGame/Player/LyraPlayerController.cpp`。

## 打开后先看哪里

从继承的 PlayerState 成员取得玩家状态，再做项目类型转换。

调用者不传 Pawn。NullAllowed 表示暂时没有玩家状态是可接受的情形。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 6 行](../../../../../../../Source/LyraGame/Player/LyraPlayerController.cpp#L6) | `ALyraPlayerController` | 由父类保留接管、创建输入组件和控制权变化的标准流程。 |
| [第 12 行](../../../../../../../Source/LyraGame/Player/LyraPlayerController.cpp#L12) | `GetLyraPlayerState` | 返回游戏模式指定的玩家状态类型。 |

## 接着看

[LyraPlayerController.h](../../../Source/LyraGame/Player/LyraPlayerController.h.md) · [LyraGameMode.cpp](../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md)
