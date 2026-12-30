# S02 第 23 课 · 体验就绪后，谁让早到的玩家继续出生？

[上一课 · 22](./22_谁让玩家等一下_HandleStartingNewPlayer.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 24](./24_三处配置怎么选_GetPawnDataForController.md)

**这一步**　在 `HandleStartingNewPlayer_Implementation` 后写游戏模式自己的 `OnExperienceLoaded`。

上节 A 加入得太早，当时函数已经返回了。**让 A 再次得到出生机会的，是第 17 课存下的回调。** 不需要手动再调一次上一课的方法。

```cpp
// 对早于体验到达的玩家补一次出生，已接管角色的玩家不会重复生成。
void ALyraGameMode::OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience)
{
    for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
    {
        // 每轮检查一个已经进入当前世界的玩家控制器。
        APlayerController* PC = Iterator->Get();
        if (PC && !PC->GetPawn() && PlayerCanRestart(PC))
        {
            RestartPlayer(PC);
        }
    }
}
```

`CurrentExperience` 由广播传入。这里直接使用“已经就绪”这个时机，实际选配置时统一走下一课的方法。函数没有返回值。

| 当前遍历到谁 | `PC->GetPawn()` | `PlayerCanRestart` | 结果 |
| --- | --- | --- | --- |
| 玩家 A 在等待 | 空 | 真 | `RestartPlayer(A)` |
| 玩家 B 已有身体 | 有值 | 不用再问 | 跳过，避免生成两个 |
| 当前不允许出生的玩家 | 空 | 假 | 这次跳过 |

`Iterator` 来自当前世界的玩家控制器列表，`Iterator->Get()` 取这一轮的对象。没有对整张地图的所有 NPC 循环生成角色。

```text
第 17 课 把 GameMode 的方法交给体验组件
第 12 课 组件执行 Broadcast(CurrentExperience)
本课     回调里找到等候的玩家 A → RestartPlayer(A)
UE       选择出生点，再回来问该生成哪个类
```

[原版第 305～321 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L305)和[UE 的 RestartPlayer](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L1247)是相接的两端。`RestartPlayer` 也用于首次出生，这里没有要求角色先死亡。

**按文件查说明**　[LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)

---

[下一课 · 24　玩家、体验、项目都有 PawnData，优先读谁？](./24_三处配置怎么选_GetPawnDataForController.md)
