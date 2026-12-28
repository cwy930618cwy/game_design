# LyraGameMode.h · 为什么需要游戏模式？

[查看声明](../../../../Source/LyraGame/GameModes/LyraGameMode.h) · [回到操作步骤](../../../01_怎么用CommonGame_按J让第二个玩家加入和离开.md)

如果关卡使用别的控制器，J 键的绑定代码就不会运行。本课用游戏模式指定控制器，这样无需修改角色蓝图。

第 8 行继承 UE 的 `AGameModeBase`，第 14 行声明构造函数。UE 创建游戏模式时传入 `FObjectInitializer`，构造函数没有返回值。[下一步看赋值](LyraGameMode.cpp.md)。
