# ModularPawn.h · 模块化 Pawn 的声明

[S02 目录](../../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPawn.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPawn.h#L11)

相对路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPawn.h`。

## 打开后先看哪里

为基础游戏模式提供默认 Pawn 类，包含组件注册与注销入口。

引擎转发生命周期事件。当前体验选择的是已有 LyraCharacter 系列角色。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 9 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPawn.h#L9) | `AModularPawn` | 为未指定具体角色的模块化游戏模式提供默认 Pawn。 |
| [第 15 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPawn.h#L15) | `PreInitializeComponents` | 引擎初始化组件前登记当前接收者。无参数，无返回值。 |
| [第 18 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPawn.h#L18) | `BeginPlay` | 开局通知扩展系统当前对象已就绪。无参数，无返回值。 |
| [第 21 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPawn.h#L21) | `EndPlay` | 离场前撤销登记，EndPlayReason 是引擎提供的离场原因。无返回值。 |

## 接着看

[ModularPawn.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPawn.cpp.md) · [ModularGameMode.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameMode.cpp.md)
