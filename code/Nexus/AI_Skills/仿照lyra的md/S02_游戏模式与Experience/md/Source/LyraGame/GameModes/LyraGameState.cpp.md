# LyraGameState.cpp · 谁真正创建体验管理组件

[S02 目录](../../../00_从体验到角色出生.md) · [第 14 课 · 谁创建体验管理组件？场上两名玩家要创建两份吗？](../../../从零开始/14_整局共用一个组件_LyraGameState.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/GameModes/LyraGameState.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameState.cpp#L32)

相对路径为 `Source/LyraGame/GameModes/LyraGameState.cpp`。

## 打开后先看哪里

UE 生成游戏状态时，在构造函数内创建体验组件。

传入默认子对象名，模板参数指定组件类型。返回值只保存在这局的游戏状态里。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 6 行](../../../../../../../Source/LyraGame/GameModes/LyraGameState.cpp#L6) | `ALyraGameState` | 每个 GameState 各自创建组件，不在玩家身上重复加载体验。 |

## 接着看

[LyraGameState.h](../../../Source/LyraGame/GameModes/LyraGameState.h.md) · [LyraExperienceManagerComponent.cpp](../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md) · [LyraGameMode.cpp](../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md)
