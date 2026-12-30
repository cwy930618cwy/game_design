# LyraPawnExtensionComponent.cpp · 从你的第 53 行往下走

[打开示例代码](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp) · [你的手写版第 53 行](../../../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L53) · [原版 Lyra 第 213 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L213)

先打开 [示例第 35～65 行](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L35)，只跟一次 `BeginPlay`。

| 行号 | 这句实际干什么 |
|---|---|
| 31 | `RegisterInitStateFeature()` 登记角色、功能名、组件。无参数、无返回值。 |
| 40 | `BindOnActorInitStateChanged(NAME_None, FGameplayTag(), false)` 监听本角色。功能名不限，阶段不限，绑定时不补发历史状态。无返回值。 |
| 43 | `TryToChangeInitState` 接收目标 `Spawned`，返回切换结果。UE 会调用第 69 行判断。 |
| 46 | `CheckDefaultInitialization()` 从这里走进第 50 行的方法体。 |
| 53 | [CheckDefaultInitializationForImplementers](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L149) 收集本角色的其他功能并调用它们的检查方法，排除自身，无参数、无返回值。 |
| 64 | `ContinueInitStateChain` 接收阶段数组。UE 逐步调用第 69 行，最后返回阶段标签。 |

### 每一步到底卡在哪里？

| 想进哪个阶段 | 本例的判断位置 | 原版对照 |
|---|---|---|
| `Spawned` | [第 78 行](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L78) 看能否拿到 Pawn。 | [第 229 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L229) |
| `DataAvailable` | [第 88～100 行](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L88) 看数据和控制器。 | [第 237 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L237) |
| `DataInitialized` | [第 108 行](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L108) 检查同角色所有登记功能。 | [第 259 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L259) |
| `GameplayReady` | [第 115 行](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L115) 允许最后一跳。 | [第 264 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L264) |

[HaveAllFeaturesReachedInitState](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L760) 接收角色、最低阶段，可选第三个参数用来排除某个功能。本例沿用 Lyra 的两参数调用，包含 `PawnExtension` 自己。到这一行时自身已经处于 `DataAvailable`，因此不会卡在自己身上。

### 收到通知和退出

原版 [HandleChangeInitState](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L272) 在这里没有额外业务，示例沿用接口的空实现。UE 通过 [ChangeFeatureInitState](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) 保存进度并通知监听者。第 126 行忽略自身，只对其他功能刚到达 `DataAvailable` 作出反应。单组件示例还有[控制器重试入口](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L134)。退出时第 144 行调用 [UnregisterInitStateFeature](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L186)，移除功能记录和监听。

[回到入口和调用图](../../../00_从灯到角色_先看这里.md) · [跟角色 A 走一遍](../../../01_角色什么时候能进GameplayReady.md)
