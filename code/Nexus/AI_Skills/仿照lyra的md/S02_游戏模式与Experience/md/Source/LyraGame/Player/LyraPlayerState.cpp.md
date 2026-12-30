# LyraPlayerState.cpp · 玩家状态的一次性选择

[S02 目录](../../../00_从体验到角色出生.md) · [第 18 课 · 为什么玩家状态也要听这一次广播？](../../../从零开始/18_玩家状态订阅就绪通知_PostInitializeComponents.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/Player/LyraPlayerState.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Player/LyraPlayerState.cpp#L167)

相对路径为 `Source/LyraGame/Player/LyraPlayerState.cpp`。

## 打开后先看哪里

在服务端或单机登记体验回调，就绪后通过所属控制器查询配置。

PostInitializeComponents 无入参。OnExperienceLoaded 收到本局体验。SetPawnData 首次写入时请求同步，不在这里生成角色。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 10 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.cpp#L10) | `PostInitializeComponents` | 只有游戏世界的服务端或单机负责选择玩家数据。 |
| [第 30 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.cpp#L30) | `OnExperienceLoaded` | 通知只表示体验已可用，最终选哪份配置仍由游戏模式统一决定。 |
| [第 39 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.cpp#L39) | `SetPawnData` | 玩家数据独立于某一次生成的 Pawn，第一次赋值后请求同步。 |
| [第 49 行](../../../../../../../Source/LyraGame/Player/LyraPlayerState.cpp#L49) | `GetLifetimeReplicatedProps` | UE 传入可写清单 OutLifetimeProps，将玩家的配置引用加入复制清单。无返回值。 |

## 接着看

[LyraPlayerState.h](../../../Source/LyraGame/Player/LyraPlayerState.h.md) · [LyraExperienceManagerComponent.cpp](../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md) · [LyraGameMode.cpp](../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md)
