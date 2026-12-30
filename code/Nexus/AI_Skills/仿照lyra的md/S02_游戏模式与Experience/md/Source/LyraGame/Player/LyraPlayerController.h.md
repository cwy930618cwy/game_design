# LyraPlayerController.h · 玩家控制器的声明

[S02 目录](../../../00_从体验到角色出生.md) · [第 03 课 · 控制器和被控制的角色，能分开看吗？](../../../从零开始/03_输入归谁管_LyraPlayerController.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/Player/LyraPlayerController.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Player/LyraPlayerController.h#L33)

相对路径为 `Source/LyraGame/Player/LyraPlayerController.h`。

## 打开后先看哪里

项目控制器沿用 CommonGame 的父类，提供带项目类型的玩家状态读取入口。

GetLyraPlayerState 不接收参数，返回关联的 ALyraPlayerState 指针，尚未关联时允许为空。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 8 行](../../../../../../../Source/LyraGame/Player/LyraPlayerController.h#L8) | `ALyraPlayerState` | 每个控制器关联自己的玩家状态。 |
| [第 12 行](../../../../../../../Source/LyraGame/Player/LyraPlayerController.h#L12) | `ALyraPlayerController` | 本地玩家通过这个控制器接管游戏模式生成的角色。 |
| [第 18 行](../../../../../../../Source/LyraGame/Player/LyraPlayerController.h#L18) | `ALyraPlayerController` | 引擎创建控制器时提供初始化器。 |
| [第 21 行](../../../../../../../Source/LyraGame/Player/LyraPlayerController.h#L21) | `GetLyraPlayerState` | 无入参，返回当前控制器的玩家状态，尚未关联时允许为空。 |

## 接着看

[LyraPlayerController.cpp](../../../Source/LyraGame/Player/LyraPlayerController.cpp.md) · [LyraPlayerState.h](../../../Source/LyraGame/Player/LyraPlayerState.h.md)
