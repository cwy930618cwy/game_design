# S02 第 28 课 · 谁选 PlayerStart，谁把控制器交给角色？

[上一课 · 27](./27_先创建再交数据_SpawnDefaultPawnAtTransform.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 29](./29_项目识别新类型_Config.md)

**这一步**　这一课只看源码。不要再写一次 SpawnActor，也不用手动调用 Possess。

游戏模式已返回刚生成的 Pawn，角色还是需要控制器。想找到交接点，从 [GameModeBase.cpp 的 RestartPlayer](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L1247) 往后读。

## 正常使用 PlayerStart 的一条路径

| UE 源码位置 | 交给下一步什么 |
| --- | --- |
| [第 1247 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L1247) `RestartPlayer` | 接收需要出生的控制器，寻找合适的开始位置 |
| [第 1270 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L1270) `RestartPlayerAtPlayerStart` | 控制器和出生点 Actor |
| [第 1301 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L1301) `SpawnDefaultPawnFor` | 为这个控制器在该出生点生成默认角色 |
| [第 1228 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L1228) `SpawnDefaultPawnAtTransform` | 把控制器与变换送到[第 27 课](./27_先创建再交数据_SpawnDefaultPawnAtTransform.md)，取回新 Pawn |
| [第 1370 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L1370) `FinishRestartPlayer` | `NewPlayer->Possess(NewPlayer->GetPawn())` 执行接管 |

## 接回 S01

```text
控制器 A 接管刚生成的 B_SimpleHeroPawn
  ├─ 角色 PossessedBy → PawnExtension.HandleControllerChanged
  └─ 本地玩家输入组件准备好 → 角色 SetupPlayerInputComponent
                               → 扩展提醒 Hero 重新检查
     Hero 与 PawnExtension 条件满足 → InitializePlayerInput → 绑定 W 和视角
```

[角色转发入口](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L64)和[输入绑定](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L165)都是你学过的 S01 代码。控制器、输入和组件开始游戏的先后会随运行方式变化，真正决定是否放行的是各自的 `CanChangeInitState`。

以前给场景实例设置的 `Auto Possess Player = Player 0` 也能让玩家接管。S02 让 GameMode 按配置创建身体，再由引擎接管。这次请让地图上只有出生点，避免旧实例先占用玩家 0。

**按文件查说明**　[LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [LyraPlayerController.cpp](../Source/LyraGame/Player/LyraPlayerController.cpp.md)

---

[下一课 · 29　资产管理、扫描规则、地图和默认模式怎么配置？](./29_项目识别新类型_Config.md)
