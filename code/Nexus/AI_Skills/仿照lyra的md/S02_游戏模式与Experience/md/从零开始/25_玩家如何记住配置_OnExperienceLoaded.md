# S02 第 25 课 · 两处同名的 OnExperienceLoaded 分别做什么？

[上一课 · 24](./24_三处配置怎么选_GetPawnDataForController.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 26](./26_拿到要生成的类_GetDefaultPawnClassForController.md)

**这一步**　回到 `Player/LyraPlayerState.cpp`，在 `PostInitializeComponents` 与 `SetPawnData` 中间插入第二个同名回调。

让玩家 A 自己记住本局分给他的配置。实际写入用的就是第 15 课的 `SetPawnData`。

```cpp
// 通知只表示体验已可用，最终选哪份配置仍由游戏模式统一决定。
void ALyraPlayerState::OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience)
{
    if (ALyraGameMode* LyraGameMode = GetWorld()->GetAuthGameMode<ALyraGameMode>())
    {
        SetPawnData(LyraGameMode->GetPawnDataForController(GetOwningController()));
    }
}
```

## 把里面那一行从右往左拆

| 表达式 | 得到什么 |
| --- | --- |
| `GetOwningController()` | 这个玩家状态所属的控制器 A |
| `LyraGameMode->GetPawnDataForController(...)` | 用 A 当入参，读取第 24 课的最终结果 |
| `SetPawnData(...)` | 把结果保存到当前 PlayerState，空指针不会覆盖有效数据 |

这里通过 `GetAuthGameMode` 找单机或服务端的规则对象。`CurrentExperience` 由委托传来，但这里不绕过游戏模式直接读默认值，避免丢掉玩家专属的选择规则。

## 两处同名方法的区别

```text
OnExperienceLoaded.Broadcast(本局体验)
  ├─ 对象是 GameMode        → 第 23 课让等待的控制器出生
  └─ 对象是 PlayerState A   → 本课把配置记在这个玩家身上
```

**不会无限互相调用。** 游戏模式回头调用的是只读的 `GetPawnData`，不会再次广播体验就绪。等这个查询返回，玩家状态才写入数据。对照[原版第 109 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Player/LyraPlayerState.cpp#L109)。

**按文件查说明**　[LyraPlayerState.cpp](../Source/LyraGame/Player/LyraPlayerState.cpp.md) · [LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md)

---

[下一课 · 26　PawnData 怎么变成 B_SimpleHeroPawn？](./26_拿到要生成的类_GetDefaultPawnClassForController.md)
