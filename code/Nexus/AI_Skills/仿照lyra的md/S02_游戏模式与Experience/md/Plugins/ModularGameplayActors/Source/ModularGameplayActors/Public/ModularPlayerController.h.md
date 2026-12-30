# ModularPlayerController.h · 控制器何时可以工作

[S02 目录](../../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h#L11)

相对路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h`。

## 打开后先看哪里

除了登记和离场，还声明 ReceivedPlayer 与 PlayerTick。

ReceivedPlayer 不接收额外参数。PlayerTick 接收本帧间隔秒数，供已有控制器组件使用。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 9 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h#L9) | `AModularPlayerController` | 让每个玩家控制器可以接收功能组件。 |
| [第 15 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h#L15) | `PreInitializeComponents` | 引擎初始化组件前登记当前接收者。无参数，无返回值。 |
| [第 18 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h#L18) | `EndPlay` | 离场前撤销登记，EndPlayReason 是引擎提供的离场原因。无返回值。 |
| [第 21 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h#L21) | `ReceivedPlayer` | 分配玩家后通知控制器组件。无参数，无返回值。 |
| [第 24 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h#L24) | `PlayerTick` | 由引擎传入本帧秒数 DeltaTime，转发给控制器组件。无返回值。 |

## 接着看

[ModularPlayerController.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerController.cpp.md) · [CommonPlayerController.h](../../../../../Plugins/CommonGame/Source/Public/CommonPlayerController.h.md)
