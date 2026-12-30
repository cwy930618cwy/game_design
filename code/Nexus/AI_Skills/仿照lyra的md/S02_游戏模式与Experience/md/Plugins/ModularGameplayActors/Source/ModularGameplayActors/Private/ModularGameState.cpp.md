# ModularGameState.cpp · 让整局状态支持组件扩展

[S02 目录](../../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameState.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameState.cpp#L11)

相对路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameState.cpp`。

## 打开后先看哪里

预初始化时登记当前 GameState，开始游戏发送 GameActorReady，退出时移除接收者。

这里的接收者是共享的游戏状态。轮到哪位玩家出生由上层 GameMode 处理。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 6 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameState.cpp#L6) | `PreInitializeComponents` | 先初始化父类，再向组件管理器登记当前对象。 |
| [第 13 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameState.cpp#L13) | `BeginPlay` | 允许扩展在父类开始游戏之前响应 GameActorReady。 |
| [第 20 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameState.cpp#L20) | `EndPlay` | 移除当前接收者，把引擎传入的离场原因交还父类。 |

## 接着看

[ModularGameState.h](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameState.h.md) · [LyraGameState.cpp](../../../../../Source/LyraGame/GameModes/LyraGameState.cpp.md)
