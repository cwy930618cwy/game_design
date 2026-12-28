# LyraGameMode.cpp · 谁把名单递给管理组件？

[查看实现](../../../../Source/LyraGame/GameModes/LyraGameMode.cpp)。构造时把 `GameStateClass` 设为 [ALyraGameState](LyraGameState.cpp.md)。等 UE 调用 `InitGameState` 时，`FindComponentByClass` 取出它身上已有的管理组件，`GetDefault` 取出 [这份玩法配置](LyraExperienceDefinition.h.md)，最后调用 [SetCurrentExperience](LyraExperienceManagerComponent.cpp.md)。
