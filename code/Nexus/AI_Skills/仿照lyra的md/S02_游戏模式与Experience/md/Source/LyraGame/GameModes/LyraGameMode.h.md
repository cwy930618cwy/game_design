# LyraGameMode.h · 谁负责安排出生

[S02 目录](../../../00_从体验到角色出生.md) · [第 16 课 · 为什么填了四个类名，仍然没看到生成角色？](../../../从零开始/16_角色出生规则_LyraGameMode.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.h#L36)

相对路径为 `Source/LyraGame/GameModes/LyraGameMode.h`。

## 打开后先看哪里

声明类型选择、初始化、就绪处理、查配置和生成角色的引擎入口。

InitGame 的 ErrorMessage 是可写参数。其他查询返回布尔值、配置指针或类。生成函数返回 Pawn 指针。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 8 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L8) | `ULyraExperienceDefinition` | 体验就绪时交给本游戏模式的配置。 |
| [第 10 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L10) | `ULyraPawnData` | 玩家状态或本局体验提供的角色数据。 |
| [第 14 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L14) | `ALyraGameMode` | 仅在服务端或单机运行，负责选择本局体验并安排玩家出生。 |
| [第 20 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L20) | `ALyraGameMode` | 引擎提供对象初始化器，指定本项目的状态、控制器和角色类型。 |
| [第 24 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L24) | `GetPawnDataForController` | 传入要生成角色的控制器，返回玩家专属配置或默认配置。未就绪时可能为空。 |
| [第 27 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L27) | `InitGame` | 引擎传入地图名、启动选项，ErrorMessage 接收出错原因。无返回值。 |
| [第 30 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L30) | `InitGameState` | 引擎创建 GameState 后订阅体验就绪通知。无参数，无返回值。 |
| [第 33 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L33) | `HandleStartingNewPlayer_Implementation` | 引擎传入新玩家 NewPlayer，体验就绪后才允许正常出生。无返回值。 |
| [第 36 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L36) | `GetDefaultPawnClassForController_Implementation` | 传入控制器，返回角色配置指定的 Pawn 类或父类的后备类型。 |
| [第 39 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L39) | `SpawnDefaultPawnAtTransform_Implementation` | 传入控制器 NewPlayer 和出生变换 SpawnTransform，返回新 Pawn，生成失败时返回空。 |
| [第 43 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L43) | `HandleMatchAssignmentIfNotExpectingOne` | 下一次计时器调度时选择本局体验。无参数，无返回值。 |
| [第 46 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L46) | `OnMatchAssignmentGiven` | 接收选中的标识 ExperienceId 和选择来源 ExperienceIdSource，交给体验组件。无返回值。 |
| [第 49 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L49) | `OnExperienceLoaded` | 体验组件传入本局体验 CurrentExperience，安排已加入且尚无 Pawn 的玩家出生。无返回值。 |
| [第 52 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.h#L52) | `IsExperienceLoaded` | 无入参，返回本局体验是否已就绪。 |

## 接着看

[LyraGameMode.cpp](../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [LyraGameState.h](../../../Source/LyraGame/GameModes/LyraGameState.h.md) · [LyraPlayerController.h](../../../Source/LyraGame/Player/LyraPlayerController.h.md) · [LyraPlayerState.h](../../../Source/LyraGame/Player/LyraPlayerState.h.md)
