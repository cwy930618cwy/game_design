# LyraExperienceManagerComponent.cpp · 解析、加载与通知

[S02 目录](../../../00_从体验到角色出生.md) · [第 10 课 · 一个主资产标识怎么变成可读取的对象？](../../../从零开始/10_拿到体验蓝图_SetCurrentExperience.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L56)

相对路径为 `Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp`。

## 打开后先看哪里

SetCurrentExperience 取得类默认对象。StartExperienceLoad 处理本机资源，完成后广播并清空本轮委托。

入参 ExperienceId 来自游戏模式。新加入者用 CallOrRegister 获得即时通知。只有准备好后才能调用 GetCurrentExperienceChecked。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 11 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L11) | `ULyraExperienceManagerComponent` | 允许组件随所属的 GameState 复制。 |
| [第 18 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L18) | `GetLifetimeReplicatedProps` | 由 UE 传入可写的复制清单 OutLifetimeProps，把当前体验加入清单。无返回值。 |
| [第 25 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L25) | `SetCurrentExperience` | 把游戏模式选中的标识解析为体验蓝图类，读取它的类默认对象。 |
| [第 41 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L41) | `OnRep_CurrentExperience` | 客户端收到服务端选定的体验后，从相同入口开始加载。 |
| [第 47 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L47) | `StartExperienceLoad` | 先设置状态，再请求本机所需的资源包。缓存命中时也要走同一完成入口。 |
| [第 82 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L82) | `OnExperienceLoadComplete` | S02 只加载体验数据，后续的功能插件激活会接在这个位置。 |
| [第 88 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L88) | `OnExperienceFullLoadCompleted` | 先标记完成，让监听者在回调里就能安全读取体验，再清空这一批委托。 |
| [第 96 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L96) | `CallOrRegister_OnExperienceLoaded` | 早到的玩家等待广播，晚到的玩家立即收到当前配置。 |
| [第 109 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L109) | `GetCurrentExperienceChecked` | 调用方先通过 IsExperienceLoaded 判断，再读取当前体验。 |
| [第 116 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp#L116) | `IsExperienceLoaded` | 选中体验与完成加载是两个时刻，两项都满足才允许出生。 |

## 接着看

[LyraExperienceManagerComponent.h](../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h.md) · [LyraGameMode.cpp](../../../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [LyraPlayerState.cpp](../../../Source/LyraGame/Player/LyraPlayerState.cpp.md)
