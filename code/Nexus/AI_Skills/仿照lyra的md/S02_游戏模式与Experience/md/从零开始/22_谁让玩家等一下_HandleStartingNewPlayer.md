# S02 第 22 课 · 体验还没加载好时，谁拦住了默认出生？

[上一课 · 21](./21_把体验交给组件_OnMatchAssignmentGiven.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 23](./23_谁让玩家继续_RestartPlayer.md)

**这一步**　在 `OnMatchAssignmentGiven` 后追加两个方法。先看第二个方法的 if。

玩家 A 已经进入地图，体验还在加载。UE 本来准备按默认流程给他一个 Pawn，但我们还不知道本局该选哪种身体。

```cpp
// 新玩家到达时读取组件状态，不在游戏模式里另外维护一份进度。
bool ALyraGameMode::IsExperienceLoaded() const
{
    return GameState->FindComponentByClass<ULyraExperienceManagerComponent>()->IsExperienceLoaded();
}

// 体验已经加载时沿用父类的出生流程，尚未加载的玩家交给就绪回调处理。
void ALyraGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
    if (IsExperienceLoaded())
    {
        Super::HandleStartingNewPlayer_Implementation(NewPlayer);
    }
}
```

## true 和 false 之后分别去哪

```text
UE 调用 HandleStartingNewPlayer(玩家 A 的控制器)
  ↓ 进入 ALyraGameMode::HandleStartingNewPlayer_Implementation
  └─ IsExperienceLoaded() → 询问 GameState 上的组件
      ├─ false  本次返回，A 仍在世界里，等第 23 课处理
      └─ true   Super::HandleStartingNewPlayer_Implementation(NewPlayer)
                   ↓
               父类检查是否旁观、能否出生，再决定是否 RestartPlayer
```

`NewPlayer` 是 UE 传入的玩家控制器。`_Implementation` 是这个可被蓝图重写的引擎事件在 C++ 中的默认实现。无出参也无返回值，决定流程的是有没有调用父类。

[UE 父类第 1074 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L1074)能看到它仍有自己的出生条件。[原版第 391 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L391)也在进父类之前看体验进度。完全就绪才加入的玩家走这里，不必等待第二次广播。

**按文件查说明**　[LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)

---

[下一课 · 23　体验就绪后，谁让早到的玩家继续出生？](./23_谁让玩家继续_RestartPlayer.md)
