# ModularGameState.h · 游戏状态的扩展入口

[S02 目录](../../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameState.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameState.h#L11)

相对路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameState.h`。

## 打开后先看哪里

声明登记、开始游戏、离场三个生命周期方法。

前两个方法无参。EndPlay 接收引擎给出的离场原因，三个方法无返回值。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 9 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameState.h#L9) | `AModularGameStateBase` | 让每局的 GameState 可以接收功能组件。 |
| [第 15 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameState.h#L15) | `PreInitializeComponents` | 引擎初始化组件前登记当前接收者。无参数，无返回值。 |
| [第 18 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameState.h#L18) | `BeginPlay` | 开局通知扩展系统当前对象已就绪。无参数，无返回值。 |
| [第 21 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameState.h#L21) | `EndPlay` | 离场前撤销登记，EndPlayReason 是引擎提供的离场原因。无返回值。 |

## 接着看

[ModularGameState.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameState.cpp.md) · [LyraGameState.h](../../../../../Source/LyraGame/GameModes/LyraGameState.h.md)
