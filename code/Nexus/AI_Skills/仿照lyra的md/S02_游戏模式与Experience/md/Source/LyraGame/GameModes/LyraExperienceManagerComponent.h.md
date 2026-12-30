# LyraExperienceManagerComponent.h · 就绪通知和进度

[S02 目录](../../../00_从体验到角色出生.md) · [第 07 课 · 谁负责说一声“体验好了”？](../../../从零开始/07_先定义就绪通知_FOnLyraExperienceLoaded.md)

[Nexus 项目文件](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h) · [Lyra 5.6 同路径对照](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L16)

相对路径为 `Source/LyraGame/GameModes/LyraExperienceManagerComponent.h`。

## 打开后先看哪里

声明单参数多播委托、三种加载状态和挂在 GameState 上的组件。

CurrentExperience 是要复制的配置对象。LoadState 只表示本机进度。OnExperienceLoaded 暂存等待回调。

## 对照文件里的声明与实现

| 位置 | 找这个名字 | 读这一行时记住什么 |
| --- | --- | --- |
| [第 8 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L8) | `ULyraExperienceDefinition` | 体验蓝图类的默认对象提供本局配置。 |
| [第 11 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L11) | `DECLARE_MULTICAST_DELEGATE_OneParam` | 体验就绪时向游戏模式和玩家状态传入同一份只读配置，监听者无返回值。 |
| [第 14 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L14) | `ELyraExperienceLoadState` | 记录整局体验的加载进度，角色自己的四个阶段仍由 S01 管理。 |
| [第 17 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L17) | `Unloaded` | 还没有开始加载。 |
| [第 19 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L19) | `Loading` | 正在等待体验引用的资源。 |
| [第 21 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L21) | `Loaded` | 可以通知游戏模式生成角色。 |
| [第 26 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L26) | `final` | 管理一次开局。服务端选体验，各端分别加载自己需要的资源。 |
| [第 32 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L32) | `ULyraExperienceManagerComponent` | 由游戏状态创建，ObjectInitializer 来自引擎。 |
| [第 35 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L35) | `SetCurrentExperience` | 游戏模式传入选定的主资产标识，首次设置时开始加载。无返回值。 |
| [第 38 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L38) | `CallOrRegister_OnExperienceLoaded` | 调用方传入一个回调，已就绪时立即执行，否则保存到加载完成。无返回值。 |
| [第 41 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L41) | `GetCurrentExperienceChecked` | 仅在已经就绪时调用。无入参，返回本局体验的只读指针。 |
| [第 44 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L44) | `IsExperienceLoaded` | 无入参，返回本机是否已经完成这局体验的加载。 |
| [第 49 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L49) | `OnRep_CurrentExperience` | 客户端收到当前体验后启动本地加载。无参数，无返回值。 |
| [第 52 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L52) | `StartExperienceLoad` | 服务端设置后或客户端收到同步后请求资源。无参数，无返回值。 |
| [第 55 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L55) | `OnExperienceLoadComplete` | 资源就绪后进入完成流程。无参数，无返回值。 |
| [第 58 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L58) | `OnExperienceFullLoadCompleted` | 标记就绪并通知等待者。无参数，无返回值。 |
| [第 62 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L62) | `CurrentExperience` | 从服务端同步体验蓝图的默认对象。各端单独记录自己的加载进度。 |
| [第 65 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L65) | `LoadState` | 新一局从未加载开始。 |
| [第 68 行](../../../../../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h#L68) | `OnExperienceLoaded` | 保存体验就绪前登记的一次性通知。 |

## 接着看

[LyraExperienceManagerComponent.cpp](../../../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md) · [LyraGameState.cpp](../../../Source/LyraGame/GameModes/LyraGameState.cpp.md) · [LyraExperienceDefinition.h](../../../Source/LyraGame/GameModes/LyraExperienceDefinition.h.md)
