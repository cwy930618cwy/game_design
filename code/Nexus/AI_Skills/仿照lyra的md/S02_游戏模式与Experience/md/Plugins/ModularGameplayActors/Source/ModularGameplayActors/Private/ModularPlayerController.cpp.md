# ModularPlayerController.cpp · 把玩家事件交给控制器组件

[S02 目录](../../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerController.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerController.cpp#L11)

相对路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerController.cpp`。

## 打开后先看哪里

玩家已分配时才发送 GameActorReady，并把 ReceivedPlayer 转给当前控制器已有的组件。

PlayerTick 传递 DeltaTime。它不轮询体验是否加载完成，体验走委托通知。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 7 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerController.cpp#L7) | `PreInitializeComponents` | 先初始化父类，再向组件管理器登记当前对象。 |
| [第 14 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerController.cpp#L14) | `EndPlay` | 移除当前接收者，把引擎传入的离场原因交还父类。 |
| [第 21 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerController.cpp#L21) | `ReceivedPlayer` | 控制器拿到玩家后才发出就绪事件，再让各控制器组件收到同一通知。 |
| [第 36 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPlayerController.cpp#L36) | `PlayerTick` | 将父类收到的帧间隔交给控制器组件。 |

## 接着看

[ModularPlayerController.h](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h.md) · [CommonPlayerController.cpp](../../../../../Plugins/CommonGame/Source/Private/CommonPlayerController.cpp.md)
