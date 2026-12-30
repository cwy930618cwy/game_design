# S02 第 17 课 · GameState 哪一步被创建，谁把回调交给它？

[上一课 · 16](./16_角色出生规则_LyraGameMode.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 18](./18_玩家状态订阅就绪通知_PostInitializeComponents.md)

**这一步**　在 `LyraGameMode.cpp` 构造函数后写 `InitGameState`。第 19 课再在它前面插入 `InitGame`。

**先划清谁创建、谁查找。** UE 创建游戏状态，游戏状态创建体验组件，游戏模式只取回已经存在的组件。

```text
AGameModeBase::PreInitializeComponents()
  ├─ 第 132 行  SpawnActor(GameStateClass) → ALyraGameState 构造
  │                                      └─ 创建体验组件
  ├─ 第 133 行  World->SetGameState(GameState)
  └─ 第 143 行  InitGameState() → 进入本课的重写
```

[打开 UE 第 116～143 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L116)，找到最后一次虚函数调用。

```cpp
// 在引擎创建的游戏状态上订阅一次加载完成通知。
void ALyraGameMode::InitGameState()
{
    Super::InitGameState();

    // 游戏状态构造时就创建了这个组件，本局所有玩家共享同一个实例。
    ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
    check(ExperienceComponent);
    ExperienceComponent->CallOrRegister_OnExperienceLoaded(
        FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
}
```

## 最后两行拆开读

1. `FOnLyraExperienceLoaded::FDelegate` 表示这一位接收者的委托类型。
2. `CreateUObject` 的第一个入参 `this` 是这个游戏模式实例，第二个入参 `&ThisClass::OnExperienceLoaded` 指向它的成员方法。返回绑定好的委托。
3. `CallOrRegister_OnExperienceLoaded` 接收该委托。如果还没选体验，它先记下这位接收者。`check` 表明所选 GameState 必须带有这个组件。

**现在并没有调用 RestartPlayer。** 等[第 12 课的广播](./12_叫醒等待者_OnExperienceLoaded.md)执行时，才可能进入[第 23 课那个回调](./23_谁让玩家继续_RestartPlayer.md)。原版同一登记处见[第 459 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L459)。

**按文件查说明**　[LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [LyraGameState.cpp](../Source/LyraGame/GameModes/LyraGameState.cpp.md)

---

[下一课 · 18　为什么玩家状态也要听这一次广播？](./18_玩家状态订阅就绪通知_PostInitializeComponents.md)
