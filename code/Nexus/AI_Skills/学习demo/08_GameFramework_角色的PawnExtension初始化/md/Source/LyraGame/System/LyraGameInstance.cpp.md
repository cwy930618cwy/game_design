# LyraGameInstance.cpp · 登记顺序不会自动推进角色

[打开示例代码](../../../../Source/LyraGame/System/LyraGameInstance.cpp) · [你的手写版第 26 行](../../../../../../学习仿照lyra项目/Source/LyraGame/System/LyraGameInstance.cpp#L26) · [原版 Lyra 第 97 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraGameInstance.cpp#L97)

顺着 [Init 第 7 行](../../../../Source/LyraGame/System/LyraGameInstance.cpp#L7) 往下看。`Super::Init()` 先让父类初始化。`GetSubsystem<UGameFrameworkComponentManager>(this)` 接收当前游戏实例，取回它的管理器指针。

[RegisterInitState](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkComponentManager.h#L349) 有三个输入参数，无出参、无返回值。把第 25 行代进去看。

| 参数 | 这次传入 | 含义 |
|---|---|---|
| `NewState` | `DataAvailable` | 要登记的阶段 |
| `bAddBefore` | `false` | 放在参照阶段后面 |
| `ExistingState` | `Spawned` | 用它作为参照 |

最终次序为 `Spawned → DataAvailable → DataInitialized → GameplayReady`。顺序让管理器能比较“是否至少到达某个阶段”。[扩展组件第 56 行](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L56) 的 `StateChain` 则告诉 UE 当前组件具体尝试哪几步。两处列出同一组标签，调用方和职责不同。

[回到入口和调用图](../../../00_从灯到角色_先看这里.md) · [跟角色 A 走一遍](../../../01_角色什么时候能进GameplayReady.md)
