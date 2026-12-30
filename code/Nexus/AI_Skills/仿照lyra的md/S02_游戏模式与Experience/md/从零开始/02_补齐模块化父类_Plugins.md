# S02 第 02 课 · 为什么写游戏模式之前，要先补两个插件？

[上一课 · 01](./01_开局是谁创建了角色_总图.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 03](./03_输入归谁管_LyraPlayerController.md)

**这一步**　只同步插件已有文件。手写时保留原来的 ModularCharacter 和 CommonGameInstance。

如果直接写 `class ALyraGameMode : public AModularGameModeBase`，第一个问题就是父类从哪来。你在 S01 复制的插件当时只包含了角色和游戏实例，主工程这次补了下面的父类。

## 在手写项目中怎么做

1. 打开[主项目 Plugins](../../../../../Plugins/)和[练习 Plugins](../../../../学习仿照lyra项目/Plugins/)，左右并排。两个窗口都能看到 `ModularGameplayActors` 和 `CommonGame`。
2. 从主工程的 [ModularGameplayActors 源码](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/) 把下表前五行的 **Public 头文件和 Private 实现文件** 放进练习目录相同位置。这个模块原有的 Build.cs 已经包含需要的依赖。
3. 打开主工程 [CommonGame/Source](../../../../../Plugins/CommonGame/Source/)，同步 `Public/CommonPlayerController.h` 和 `Private/CommonPlayerController.cpp`。
4. 对照 [CommonGame.Build.cs](../../../../../Plugins/CommonGame/Source/CommonGame.Build.cs) 把 `ModularGameplayActors` 加进公开依赖。再对照 [CommonGame.uplugin](../../../../../Plugins/CommonGame/CommonGame.uplugin) 的 `Plugins` 数组启用同名插件。一个告诉编译器从哪里找父类，另一个声明插件之间的依赖。
5. 跳过 `Binaries` 和 `Intermediate`。第一轮只要能顺着下面的继承关系找到头文件即可。

| 同名 .h 和 .cpp | 这层封装交给谁用 |
| --- | --- |
| [ModularGameMode](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameMode.h) | `ALyraGameMode` 继承 `AModularGameModeBase` |
| [ModularGameState](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameState.h) | `ALyraGameState` 继承 `AModularGameStateBase` |
| [ModularPawn](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPawn.h) | 模块化游戏模式的通用默认 Pawn，项目层会替换 |
| [ModularPlayerState](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h) | `ALyraPlayerState` 继承它 |
| [ModularPlayerController](../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h) | `ACommonPlayerController` 继承它 |
| [CommonPlayerController](../../../../../Plugins/CommonGame/Source/Public/CommonPlayerController.h) | `ALyraPlayerController` 继承它 |

```text
UE 的 APlayerController
  └─ AModularPlayerController   注册接收组件，通知扩展玩家已就绪
       └─ ACommonPlayerController    保留 CommonGame 的公共父类位置
            └─ ALyraPlayerController     下一课写这一层
```

原版 CommonGame 还会通知 `UCommonLocalPlayer`。S02 暂时沿用 S01 已有的本地玩家，只保留父类和已有的接管流程。插件双方的头文件与实现已一起提供，按文末文件说明可以继续查。

**按文件查说明**　[CommonGame.uplugin](../Plugins/CommonGame/CommonGame.uplugin.md) · [CommonGame.Build.cs](../Plugins/CommonGame/Source/CommonGame.Build.cs.md) · [ModularGameMode.h](../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameMode.h.md) · [ModularGameState.h](../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularGameState.h.md) · [ModularPlayerController.h](../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerController.h.md) · [ModularPlayerState.h](../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPlayerState.h.md) · [ModularPawn.h](../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularPawn.h.md) · [CommonPlayerController.h](../Plugins/CommonGame/Source/Public/CommonPlayerController.h.md)

---

[下一课 · 03　控制器和被控制的角色，能分开看吗？](./03_输入归谁管_LyraPlayerController.md)
