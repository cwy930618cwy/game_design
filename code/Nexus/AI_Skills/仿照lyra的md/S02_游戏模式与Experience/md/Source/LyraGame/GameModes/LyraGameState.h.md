# LyraGameState.h · 每局共享的对象

[S02 目录](../../../00_从体验到角色出生.md) · [第 14 课 · 谁创建体验管理组件？场上两名玩家要创建两份吗？](../../../从零开始/14_整局共用一个组件_LyraGameState.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/GameModes/LyraGameState.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameState.h#L27)

相对路径为 `Source/LyraGame/GameModes/LyraGameState.h`。

## 打开后先看哪里

在 ALyraGameState 上保存唯一的 ExperienceManagerComponent 默认子对象。

构造函数接收 ObjectInitializer。成员为私有，其他对象通过按类型查找取得组件。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 8 行](../../../../../../../Source/LyraGame/GameModes/LyraGameState.h#L8) | `ULyraExperienceManagerComponent` | 体验管理组件挂在每局共享的游戏状态上。 |
| [第 12 行](../../../../../../../Source/LyraGame/GameModes/LyraGameState.h#L12) | `ALyraGameState` | 由游戏模式指定，服务端和客户端都能访问这一局的游戏状态。 |
| [第 18 行](../../../../../../../Source/LyraGame/GameModes/LyraGameState.h#L18) | `ALyraGameState` | 引擎提供初始化器，创建这局游戏唯一的体验管理组件。 |
| [第 23 行](../../../../../../../Source/LyraGame/GameModes/LyraGameState.h#L23) | `ExperienceManagerComponent` | 当前游戏状态拥有的默认子对象，游戏模式和玩家状态按类型找到它。 |

## 接着看

[LyraGameState.cpp](../../../Source/LyraGame/GameModes/LyraGameState.cpp.md) · [LyraExperienceManagerComponent.h](../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h.md)
