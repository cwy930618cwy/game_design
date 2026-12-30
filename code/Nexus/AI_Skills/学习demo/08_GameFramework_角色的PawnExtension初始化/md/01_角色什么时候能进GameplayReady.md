# 角色 A 什么时候能进 GameplayReady？

[回到入口和调用图](./00_从灯到角色_先看这里.md) · [打开本例核心代码](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)

假设单机中有一个角色 A，身上只有 `PawnExtension` 参与这套初始化。已经选了 `PawnData`，控制器稍后才接管。先把手指放在 [角色扩展组件的 BeginPlay](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L35)。

## 1. 游戏实例先登记顺序，角色再登记自己的功能

| 谁执行 | 调用 | 记录的内容 |
|---|---|---|
| [游戏实例 Init](../Source/LyraGame/System/LyraGameInstance.cpp#L20) | `RegisterInitState` | 在该游戏实例里，哪些阶段在前，哪些在后。 |
| [角色构造函数](../Source/LyraGame/Character/LyraCharacter.cpp#L10) | `CreateDefaultSubobject` | 给角色 A 创建自己的扩展组件对象。 |
| [扩展组件 OnRegister](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L26) | `RegisterInitStateFeature` | 把“角色 A、PawnExtension、这个组件”登记在一起。阶段还为空。 |

**创建组件用的 `PawnExtensionComponent` 是子对象名，登记时用的 `PawnExtension` 是功能名。** 管理器查的是 [GetFeatureName() 返回的名字](../Source/LyraGame/Character/LyraPawnExtensionComponent.h#L24)。

## 2. 第一次询问，为什么数据还没齐也能进 Spawned？

[第 43 行](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L43) 的 `TryToChangeInitState(InitState_Spawned)` 只问这一个目标。UE 在 [接口第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L84) 调用你熟悉的 `CanChangeInitState`。电源用 `GetOwner()`，这里取的是 `GetPawn<APawn>()`。

```text
当前阶段为空，目标为 Spawned
    ↓
能找到角色 A → 返回 true
    ↓
管理器把角色 A 的 PawnExtension 记成 Spawned
```

你的[手写版第 69 行](../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L69) 已经有这条规则。手写版还没有重写 `CheckDefaultInitialization` 和 `OnActorInitStateChanged`，所以现有流程到这里就停了。

## 3. 角色还缺控制器时，哪一行返回 false？

从本例 [第 46 行](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L46) 进入 [CheckDefaultInitialization](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L50)。第 53 行先请同一个角色的其他功能尝试推进。本例只有一个组件，这次没有其他对象可调用。

第 64 行进入 `ContinueInitStateChain`。UE 在 [第 122 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122) 调用 [CanChangeInitState](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L69)。把值代入。

```text
CurrentState = Spawned，DesiredState = DataAvailable
    第 88 行   有没有 PawnData？    有，继续
    第 94 行   是单机权威端吗？     是，需要看控制器
    第 96 行   能取得控制器吗？      还不能，返回 false
    结果       管理器仍记着 Spawned
```

`ChainIndex++` 只让循环继续浏览数组。下一项的起点是 `DataAvailable`，角色仍在 `Spawned`，所以不会跳过条件直接进 `DataInitialized`。

## 4. 没有计时器，谁让它重新执行？

[原版 Lyra 的 PossessedBy](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L212) 给了一个真实入口。示例仅取出其中与角色初始化相关的两句。

```text
控制器接管角色 A
  → ALyraCharacter::PossessedBy(NewController)
      → Super::PossessedBy(NewController)        父类完成接管
      → PawnExtComponent->HandleControllerChanged()
          → CheckDefaultInitialization()
              → ContinueInitStateChain(StateChain)
                  → UE 再次调用 CanChangeInitState(...)
```

[角色第 20 行](../Source/LyraGame/Character/LyraCharacter.cpp#L20) → [扩展组件第 137 行](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L137) → [第 64 行](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L64) → [第 96 行](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L96)。

| 本次检查 | 为什么能过 | 管理器写下的阶段 |
|---|---|---|
| `Spawned → DataAvailable` | 数据已选好，现在也有控制器。 | `DataAvailable` |
| `DataAvailable → DataInitialized` | [第 108 行](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L108) 检查同一角色所有登记功能。这里只有 PawnExtension，自己已经满足要求。 | `DataInitialized` |
| `DataInitialized → GameplayReady` | [第 115 行](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L115) 直接允许。 | `GameplayReady` |

因此**同一次重试可以连过三步**。如果控制器更早接管，开局时就可能一次走完。若接管时还没有 `Spawned`，阶段数组也不会凭空替角色补上第一步，仍由 `BeginPlay` 发起。

## 5. 为什么还需要 BindOnActorInitStateChanged？

[第 40 行](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L40) 订阅同一角色上各功能的变化。管理器通知时进入 [第 123 行](../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L123)，判断发生变化的是谁。

| 这次谁发生变化 | 会走到第 129 行重试吗 |
|---|---|
| 自己的 `PawnExtension` 到达 `DataAvailable` | 不会。功能名与自己相同。 |
| 同一个角色上的其他功能到达 `DataAvailable` | 会。可能刚好补齐了等待的最后一项。 |
| 角色 B 身上的功能发生变化 | 不会。角色 A 的监听限定在自己的 Actor 上。 |

这个示例只有 `PawnExtension`。当前例子里的实际重试来自控制器接管。想看第二个参与者，原版 [LyraHeroComponent 第 211 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L211) 监听 PawnExtension，收到 [DataInitialized 通知](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L186) 以后会检查 Hero 自己的进度。

## 6. 怎样在现有 Nexus 工程里对照？

这里只给出已有工程的查看位置，不需要把同名文件复制回来。

1. 打开 [主工程的角色扩展组件源码](../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.cpp)，搜 `CheckDefaultInitialization` 和 `HaveAllFeaturesReachedInitState`。主工程还包含其他组件，进度可能需要等待 Hero。
2. 在内容浏览器打开 `Characters/Heroes/B_Hero_Default`，选中继承的 `PawnExtensionComponent`，在详情中找 `Pawn Data`。现有角色数据资产位于 `Characters/Heroes/SimplePawnData/SimplePawnData`。只查看即可。
3. 回到本例推演。若 `PawnData` 为空，哪怕已有控制器也会停在第 90 行。只靠“经过两秒”不会改变任何条件。本例按开局前已指定数据的方式设计，原版另有 [SetPawnData 和 OnRep_PawnData](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L76) 处理运行时收到数据的场景。
