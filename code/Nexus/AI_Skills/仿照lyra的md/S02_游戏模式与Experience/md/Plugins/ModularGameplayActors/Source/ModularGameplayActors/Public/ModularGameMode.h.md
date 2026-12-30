# ModularGameMode.h · 模块化游戏模式父类

[S02 目录](../../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameMode.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameMode.h#L11)

相对路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameMode.h`。

## 打开后先看哪里

声明 AModularGameModeBase，LyraGameMode 直接继承它。

ObjectInitializer 由引擎传入。这里配对的是 GameModeBase 和 GameStateBase 两个体系。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 9 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameMode.h#L9) | `AModularGameModeBase` | 为基础游戏模式指定能接收功能组件的父类。 |
| [第 15 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameMode.h#L15) | `AModularGameModeBase` | 引擎提供初始化器，构造函数设置四个默认类型。 |

## 接着看

[ModularGameMode.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameMode.cpp.md) · [LyraGameMode.h](../../../../../Source/LyraGame/GameModes/LyraGameMode.h.md)
