# 原版 Lyra 的哪个文件负责哪一步？

看懂 Demo 04 后，回到 Lyra 只追一条线。

| 步骤 | 本机 Lyra 5.6 源码 | Demo 04 里读哪里 |
| --- | --- | --- |
| 选玩法 | [LyraGameMode.cpp](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L133) 可以从关卡设置取玩法 ID，第 297 行交给管理组件 | [LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp) 直接传一份 C++ 默认配置 |
| 装管理组件 | [LyraGameState.cpp 第 32 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameState.cpp#L32) 创建组件 | [LyraGameState.cpp](../Source/LyraGame/GameModes/LyraGameState.cpp) |
| 读名单 | [LyraExperienceDefinition.h](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceDefinition.h) 里的 `GameFeaturesToEnable` | [LyraExperienceDefinition.h](../Source/LyraGame/GameModes/LyraExperienceDefinition.h) 只填 `ShooterTests` |
| 打开 | [LyraExperienceManagerComponent.cpp 第 231 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L231) 查地址，第 269 行激活 | [SetCurrentExperience](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp) |
| 关闭 | [同文件第 390 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L390) 在 `EndPlay` 中按需停用 | [EndPlay](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp) |

原版会解析玩法资产、合并额外的动作集、等待加载完成，并协调多个游戏实例的使用次数。本例按单机一局简化，把名单直接写进 C++，在 `InitGameState` 交给组件。S01 只有模块化角色父类，所以这里的 GameMode 和 GameState 直接继承 UE 的两个基础类。

插件里的[两句打印](Plugins/GameFeatures/ShooterTests/Source/ShooterTestsRuntime/Private/ShooterTestsSubsystem.cpp.md)是教学用的状态监听。UE 报告激活完成时打印「进入了」，开始停用时打印「取消了」。停用不等于把模块从内存里卸载。

[回到最简单的操作步骤](00_点运行进入_点停止取消.md)
