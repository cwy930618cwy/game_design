# ModularPawn.cpp · 模块化 Pawn 的登记过程

[S02 目录](../../../../../00_从体验到角色出生.md) · [第 02 课 · 为什么写游戏模式之前，要先补两个插件？](../../../../../从零开始/02_补齐模块化父类_Plugins.md)

[Nexus 项目文件](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPawn.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPawn.cpp#L8)

相对路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPawn.cpp`。

## 打开后先看哪里

以 this 为目标登记接收者，在 BeginPlay 前发布就绪通知。

EndPlayReason 从 UE 传入并交给父类。这里不创建 Hero 组件。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 6 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPawn.cpp#L6) | `PreInitializeComponents` | 先初始化父类，再向组件管理器登记当前对象。 |
| [第 13 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPawn.cpp#L13) | `BeginPlay` | 允许扩展在父类开始游戏之前响应 GameActorReady。 |
| [第 20 行](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularPawn.cpp#L20) | `EndPlay` | 移除当前接收者，把引擎传入的离场原因交还父类。 |

## 接着看

[ModularPawn.h](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPawn.h.md) · [ModularGameMode.cpp](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameMode.cpp.md)
