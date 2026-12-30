# S02 第 21 课 · 从哪一行跳回第 10 课的 SetCurrentExperience？

[上一课 · 20](./20_选择本局体验_HandleMatchAssignment.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 22](./22_谁让玩家等一下_HandleStartingNewPlayer.md)

**这一步**　在第 20 课方法后面追加 `OnMatchAssignmentGiven`。

上节只得到了一个标识。它怎样进入早已写好的体验组件？请盯住这段最后一个箭头。

```cpp
// 把选定的体验交给游戏状态，资源缺失时报告标识和来源。
void ALyraGameMode::OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource)
{
    if (!ensureMsgf(ULyraAssetManager::Get().GetPrimaryAssetPath(ExperienceId).IsValid(),
        TEXT("未找到体验 %s，选择来源 %s。请检查主资产扫描目录。"), *ExperienceId.ToString(), *ExperienceIdSource))
    {
        return;
    }

    // 取得之前登记回调的同一个组件。
    ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
    ExperienceComponent->SetCurrentExperience(ExperienceId);
}
```

- `ExperienceId` 是主资产标识。用 `GetPrimaryAssetPath` 查询，如果连后备体验也找不到，就在这里留下带标识和来源的诊断，不继续读空对象。
- `ExperienceIdSource` 只说明这次选择取自哪里，例如 `Default`。它不参与生成角色。
- `GameState` 是 UE 在第 17 课创建的对象。按类型查到的组件，正是前面保存两个委托的那一个。

```text
GameMode::HandleMatchAssignmentIfNotExpectingOne
  → GameMode::OnMatchAssignmentGiven(标识, 来源)
    → ExperienceComponent->SetCurrentExperience(标识)
      → 第 10 课读取蓝图默认对象
      → 第 11 课请求资源
      → 第 12 课标记 Loaded 并广播
```

[打开原版第 297 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L297)与[项目的调用处](../../../../../Source/LyraGame/GameModes/LyraGameMode.cpp#L95)对照。此处不传控制器和出生位置，它只选定整局共同的体验。玩家何时进入则有早晚之分。

**按文件查说明**　[LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)

---

[下一课 · 22　体验还没加载好时，谁拦住了默认出生？](./22_谁让玩家等一下_HandleStartingNewPlayer.md)
