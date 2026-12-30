# S02 第 18 课 · 为什么玩家状态也要听这一次广播？

[上一课 · 17](./17_游戏模式订阅就绪通知_InitGameState.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 19](./19_选体验的起点_InitGame.md)

**这一步**　在 `Player/LyraPlayerState.cpp` 的包含区之后、`SetPawnData` 之前插入此方法。

这一课把第二位接收者放进第 13 课的列表。虽然写法相似，但 `this` 指的是玩家 A 的状态对象。

```cpp
// 只有游戏世界的服务端或单机负责选择玩家数据。
void ALyraPlayerState::PostInitializeComponents()
{
    Super::PostInitializeComponents();

    // 编辑器预览世界没有这一局的游戏模式。
    UWorld* World = GetWorld();
    if (World && World->IsGameWorld() && World->GetNetMode() != NM_Client)
    {
        // 与游戏模式订阅同一个 GameState 上的体验组件。
        AGameStateBase* GameState = World->GetGameState();
        // 在使用其他游戏模式的关卡里，可能没有这个组件。
        if (ULyraExperienceManagerComponent* ExperienceComponent = GameState ? GameState->FindComponentByClass<ULyraExperienceManagerComponent>() : nullptr)
        {
            ExperienceComponent->CallOrRegister_OnExperienceLoaded(
                FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
        }
    }
}
```

| 一行代码 | 这一行帮你确定了什么 |
| --- | --- |
| `Super::PostInitializeComponents()` | 父类完成各组件的初始化 |
| `World->IsGameWorld()` | 排除只拿来预览的世界 |
| `World->GetNetMode() != NM_Client` | 由单机或服务端选择配置，客户端等同步 |
| `World->GetGameState()` | 找到本局共享状态 |
| `FindComponentByClass` | 找到第 14 课的体验组件 |
| `CreateUObject(this, ...)` | 绑定的是当前玩家状态自己的回调 |

```text
GameState 上的体验组件
  └─ OnExperienceLoaded 列表
      ├─ 目标对象 = GameMode          方法 = ALyraGameMode::OnExperienceLoaded
      └─ 目标对象 = 玩家 A 的状态      方法 = ALyraPlayerState::OnExperienceLoaded
```

如果玩家加入得晚，这个方法还没返回，第 13 课的 `Execute` 就可能直接进入自己的回调。**逻辑不能假设游戏模式和玩家状态的回调有固定顺序。** [原版第 167 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Player/LyraPlayerState.cpp#L167)也在玩家状态组件初始化后登记。

**按文件查说明**　[LyraPlayerState.cpp](../Source/LyraGame/Player/LyraPlayerState.cpp.md) · [LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)

---

[下一课 · 19　为什么 InitGame 把选择工作留到下一次调度？](./19_选体验的起点_InitGame.md)
