# LyraGameState.h · 管理组件放在哪里？

[查看声明](../../../../Source/LyraGame/GameModes/LyraGameState.h)。`ExperienceManagerComponent` 保存本局玩法管理组件的指针，构造函数接收 UE 传来的对象初始化器。每局只需一份管理组件，场上角色数量不影响它。[看创建位置](LyraGameState.cpp.md)。
