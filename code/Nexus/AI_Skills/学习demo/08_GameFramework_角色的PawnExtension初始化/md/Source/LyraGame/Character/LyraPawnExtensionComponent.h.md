# LyraPawnExtensionComponent.h · 谁提供方法，谁来调用

[打开示例代码](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h) · [你的手写版第 20 行](../../../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L20) · [原版 Lyra 第 39 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L39)

看 [第 11 行](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h#L11)。`UPawnComponent` 提供 `GetPawn` 和 `GetController`。`IGameFrameworkInitStateInterface` 提供初始化流程。UE 会通过重写的方法回到这个组件。

| 方法 | 谁调用 | 参数和结果 |
|---|---|---|
| `GetFeatureName` | 接口登记和查进度时 | 无参数，返回 `PawnExtension`。 |
| `CanChangeInitState` | [UE 第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L84) 或 [第 122 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122) | 传入管理器、当前阶段、目标阶段，返回 `bool`。 |
| `CheckDefaultInitialization` | 开局、控制器接管、其他功能的数据就绪时 | 无参数、无返回值。从已有进度继续。 |
| `OnActorInitStateChanged` | [管理器的订阅回调](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L223) | 只读的 `Params` 带来所属角色、功能名、实现者和新阶段，无返回值。 |
| `HandleControllerChanged` | [角色的 PossessedBy](../../../../Source/LyraGame/Character/LyraCharacter.cpp#L20) | 无参数、无返回值。再次调用检查。 |
| `OnRegister / BeginPlay / EndPlay` | UE 生命周期回调 | 前两个无参数。最后一个接收离场原因。全部返回 `void`。 |

你手写版已经有第一条切换规则。对比 [手写声明](../../../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L41) 和 [本例第 30～40 行](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h#L30)，重点看新增的 `override`。接口里 [CheckDefaultInitialization](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L59) 和 [OnActorInitStateChanged](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L65) 默认都是空实现。

[回到入口和调用图](../../../00_从灯到角色_先看这里.md) · [跟角色 A 走一遍](../../../01_角色什么时候能进GameplayReady.md)
