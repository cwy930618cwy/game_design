# LyraGameMode.cpp · 从选择体验到生成角色

[S02 目录](../../../00_从体验到角色出生.md) · [第 19 课 · 为什么 InitGame 把选择工作留到下一次调度？](../../../从零开始/19_选体验的起点_InitGame.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L80)

相对路径为 `Source/LyraGame/GameModes/LyraGameMode.cpp`。

## 打开后先看哪里

InitGame 安排选择，InitGameState 登记回调。体验未就绪时暂缓出生，就绪后 RestartPlayer。

第一次出生可能尚无玩家专属数据，按当前体验取默认值。SpawnDefaultPawnAtTransform 暂缓构造、传入数据、完成生成。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 18 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L18) | `ALyraGameMode` | 填写类型。对象的创建与控制器的接管仍由 UE 负责。 |
| [第 28 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L28) | `InitGame` | 父类先处理地图和选项，再排到下一次调度，让 GameState 有机会先完成创建。 |
| [第 35 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L35) | `InitGameState` | 在引擎创建的游戏状态上订阅一次加载完成通知。 |
| [第 47 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L47) | `HandleMatchAssignmentIfNotExpectingOne` | 依次读取地图选项、关卡默认值、项目的默认体验。日常点击运行无需传参。 |
| [第 85 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L85) | `OnMatchAssignmentGiven` | 把选定的体验交给游戏状态，资源缺失时报告标识和来源。 |
| [第 99 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L99) | `IsExperienceLoaded` | 新玩家到达时读取组件状态，不在游戏模式里另外维护一份进度。 |
| [第 105 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L105) | `HandleStartingNewPlayer_Implementation` | 体验已经加载时沿用父类的出生流程，尚未加载的玩家交给就绪回调处理。 |
| [第 114 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L114) | `OnExperienceLoaded` | 对早于体验到达的玩家补一次出生，已接管角色的玩家不会重复生成。 |
| [第 128 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L128) | `GetPawnDataForController` | 先找玩家保存的配置。首次出生时玩家状态也可能仍在等同一场广播。 |
| [第 153 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L153) | `GetDefaultPawnClassForController_Implementation` | 返回本次要生成的蓝图类。没有指定类时交回引擎的默认选择。 |
| [第 166 行](../../../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L166) | `SpawnDefaultPawnAtTransform_Implementation` | 推迟完成构造，把角色数据交给 S01 的扩展组件，再让 UE 继续进入游戏。 |

## 接着看

[LyraGameMode.h](../../../Source/LyraGame/GameModes/LyraGameMode.h.md) · [LyraExperienceManagerComponent.cpp](../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md) · [LyraPlayerState.cpp](../../../Source/LyraGame/Player/LyraPlayerState.cpp.md) · [SimplePawnData.uasset](../../../Content/Characters/Heroes/SimplePawnData/SimplePawnData.uasset.md)
