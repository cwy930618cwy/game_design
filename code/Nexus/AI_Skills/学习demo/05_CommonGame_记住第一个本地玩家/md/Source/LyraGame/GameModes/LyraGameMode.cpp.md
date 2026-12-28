# LyraGameMode.cpp · 哪一行让 UE 用上这个控制器？

[打开第 9 行](../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L9) · [回到操作步骤](../../../01_怎么用CommonGame_按J让第二个玩家加入和离开.md)

第 1–2 行引入游戏模式和玩家控制器的声明。第 5–6 行把 UE 给的初始化器交给父类。

```cpp
// 第 9 行。指定以后创建玩家控制器时使用的类型。
PlayerControllerClass = ALyraPlayerController::StaticClass();
```

这行只选择类型。等 UE 为本地玩家创建并初始化控制器时，才会进入 [SetupInputComponent](../Player/LyraPlayerController.cpp.md)，把 J 和 `ToggleSecondPlayer` 连起来。

对照 [Lyra 原版第 38 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L38)。本课省去其他角色、网络和比赛初始化配置。
