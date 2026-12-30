# ModularGameMode.cpp · 四个默认类型的来源

[S02 目录](../../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameMode.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameMode.cpp#L12)

相对路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameMode.cpp`。

## 打开后先看哪里

先填入模块化状态、控制器、玩家状态和 Pawn 类型。

子类构造时会再次选择 Lyra 的四个类型。写入类信息并不会生成对象。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 9 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameMode.cpp#L9) | `AModularGameModeBase` | 先提供通用类型，具体项目可以在子类构造函数中替换它们。 |

## 接着看

[ModularGameState.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameState.cpp.md) · [ModularPlayerController.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerController.cpp.md) · [ModularPlayerState.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerState.cpp.md) · [ModularPawn.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPawn.cpp.md) · [LyraGameMode.cpp](../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md)
