# ModularPlayerState.cpp · 通知玩家状态组件

[S02 目录](../../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerState.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerState.cpp#L11)

相对路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerState.cpp`。

## 打开后先看哪里

登记、通知就绪、离场注销。Reset 让已有的玩家状态组件一起重置。

GetComponents 填充局部数组。每个元素只来自当前玩家状态，另一名玩家的组件不会被遍历。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 7 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerState.cpp#L7) | `PreInitializeComponents` | 先初始化父类，再向组件管理器登记当前对象。 |
| [第 14 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerState.cpp#L14) | `BeginPlay` | 允许扩展在父类开始游戏之前响应 GameActorReady。 |
| [第 21 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerState.cpp#L21) | `EndPlay` | 移除当前接收者，把引擎传入的离场原因交还父类。 |
| [第 28 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerState.cpp#L28) | `Reset` | 先执行引擎重置，再逐个通知玩家状态组件。 |

## 接着看

[ModularPlayerState.h](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h.md) · [LyraPlayerState.cpp](../../../../../Source/LyraGame/Player/LyraPlayerState.cpp.md)
