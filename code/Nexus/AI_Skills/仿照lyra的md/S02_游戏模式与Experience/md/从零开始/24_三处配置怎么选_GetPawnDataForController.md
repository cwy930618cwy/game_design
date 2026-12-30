# S02 第 24 课 · 玩家、体验、项目都有 PawnData，优先读谁？

[上一课 · 23](./23_谁让玩家继续_RestartPlayer.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 25](./25_玩家如何记住配置_OnExperienceLoaded.md)

**这一步**　在 `LyraGameMode.cpp` 的 `OnExperienceLoaded` 后追加 `GetPawnDataForController`。

整套自动出生最值得多看一遍的是这个查询。**输入是一位控制器，返回的是一份角色配置。** 它不生成角色，也不修改玩家状态。

```cpp
// 先找玩家保存的配置。首次出生时玩家状态也可能仍在等同一场广播。
const ULyraPawnData* ALyraGameMode::GetPawnDataForController(const AController* InController) const
{
    if (InController)
    {
        if (const ALyraPlayerState* LyraPS = InController->GetPlayerState<ALyraPlayerState>())
        {
            if (const ULyraPawnData* PawnData = LyraPS->GetPawnData<ULyraPawnData>())
            {
                return PawnData;
            }
        }
    }

    // 还没有个人配置时，先读体验的默认值，最后才用项目后备值。
    const ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
    if (ExperienceComponent->IsExperienceLoaded())
    {
        // 从组件取出已经加载的体验类默认对象。
        const ULyraExperienceDefinition* Experience = ExperienceComponent->GetCurrentExperienceChecked();
        return Experience->DefaultPawnData ? Experience->DefaultPawnData.Get() : ULyraAssetManager::Get().GetDefaultPawnData();
    }
    return nullptr;
}
```

## 拿 A 的第一次出生走一遍

```text
A 的控制器
  └─ A 的 LyraPlayerState 已保存 PawnData 吗？
      ├─ 有 → 返回玩家自己的配置
      └─ 没有 → 体验加载好了吗？
                 ├─ 没有 → 返回 nullptr
                 └─ 好了 → Experience.DefaultPawnData 有值吗？
                            ├─ 有 → 返回 SimplePawnData
                            └─ 空 → 查项目的 LyraAssetManager.DefaultPawnData
```

`InController` 来自正在为谁生成角色的调用者。`GetPlayerState<ALyraPlayerState>()` 得到玩家的状态实例，`GetPawnData<ULyraPawnData>()` 读其中的成员。两个尖括号表达“期望哪种类型”。

## 为什么一定要有第二条路

- 如果第 23 课先收到通知，A 的玩家状态可能还是空的，此时可以直接从已加载的体验读取。
- 如果第 25 课先收到通知，玩家状态先保存了一份引用。之后再查可以走第一条路。

两个默认字段都叫 `DefaultPawnData`，一个在体验蓝图里，一个在 `DefaultGame.ini` 里。`条件 ? 真时取的值 : 假时取的值` 在本页末尾只做这个选择。原版见[第 45～78 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L45)。

**按文件查说明**　[LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [LyraPlayerState.cpp](../Source/LyraGame/Player/LyraPlayerState.cpp.md) · [LyraAssetManager.cpp](../Source/LyraGame/System/LyraAssetManager.cpp.md)

---

[下一课 · 25　两处同名的 OnExperienceLoaded 分别做什么？](./25_玩家如何记住配置_OnExperienceLoaded.md)
