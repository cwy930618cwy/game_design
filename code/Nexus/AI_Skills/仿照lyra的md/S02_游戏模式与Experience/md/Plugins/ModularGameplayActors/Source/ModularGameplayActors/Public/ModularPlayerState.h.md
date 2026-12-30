# ModularPlayerState.h · 模块化玩家状态

[S02 目录](../../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h#L13)

相对路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h`。

## 打开后先看哪里

定义可以被扩展的玩家状态父类，区分重置和退出。

Reset 无参数，重置当前玩家。EndPlay 接收离场原因。S02 尚未引入跨关卡的组件属性拷贝。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 9 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h#L9) | `AModularPlayerState` | 让每位玩家的 PlayerState 可以接收功能组件。 |
| [第 15 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h#L15) | `PreInitializeComponents` | 引擎初始化组件前登记当前接收者。无参数，无返回值。 |
| [第 18 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h#L18) | `BeginPlay` | 开局通知扩展系统当前对象已就绪。无参数，无返回值。 |
| [第 21 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h#L21) | `EndPlay` | 离场前撤销登记，EndPlayReason 是引擎提供的离场原因。无返回值。 |
| [第 24 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h#L24) | `Reset` | 玩家状态重置时同步重置它的组件。无参数，无返回值。 |

## 接着看

[ModularPlayerState.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerState.cpp.md) · [LyraPlayerState.h](../../../../../Source/LyraGame/Player/LyraPlayerState.h.md)
