# S02 第 20 课 · 地图没填体验时，默认蓝图从哪来？

[上一课 · 19](./19_选体验的起点_InitGame.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 21](./21_把体验交给组件_OnMatchAssignmentGiven.md)

**这一步**　接在 `InitGameState` 后，写 `HandleMatchAssignmentIfNotExpectingOne`。本节先看默认分支。

**假设你什么参数都没传，地图也没选体验。** 对照代码最下面那个 `if`，你会看到项目默认选中的名字 `B_LyraDefaultExperience`。

```cpp
// 依次读取地图选项、关卡默认值、项目的默认体验。日常点击运行无需传参。
void ALyraGameMode::HandleMatchAssignmentIfNotExpectingOne()
{
    // 由原生类型名与具体体验蓝图的资产名共同组成。
    FPrimaryAssetId ExperienceId;
    // 记录本次使用的选择来源，方便定位配置问题。
    FString ExperienceIdSource;
    // 扫描表中的类型名来自体验定义的原生类。
    const FPrimaryAssetType ExperienceType(ULyraExperienceDefinition::StaticClass()->GetFName());

    if (UGameplayStatics::HasOption(OptionsString, TEXT("Experience")))
    {
        // 读取打开地图时可选的 Experience 参数。
        const FString ExperienceFromOptions = UGameplayStatics::ParseOption(OptionsString, TEXT("Experience"));
        ExperienceId = FPrimaryAssetId(ExperienceType, FName(*ExperienceFromOptions));
        ExperienceIdSource = TEXT("OptionsString");
    }

    // 旧地图可能仍然使用 UE 自带的世界设置，此时继续走默认体验。
    if (!ExperienceId.IsValid())
    {
        if (const ALyraWorldSettings* TypedWorldSettings = Cast<ALyraWorldSettings>(GetWorldSettings()))
        {
            ExperienceId = TypedWorldSettings->GetDefaultGameplayExperience();
            ExperienceIdSource = TEXT("WorldSettings");
        }
    }

    // 沿用 Lyra 的默认体验名。具体角色由该体验的数据决定。
    if (!ExperienceId.IsValid() || !ULyraAssetManager::Get().GetPrimaryAssetPath(ExperienceId).IsValid())
    {
        ExperienceId = FPrimaryAssetId(ExperienceType, TEXT("B_LyraDefaultExperience"));
        ExperienceIdSource = TEXT("Default");
    }

    OnMatchAssignmentGiven(ExperienceId, ExperienceIdSource);
}
```

## 按一次普通开局代入

| 这一步 | 你的 MainMap 走哪条路 |
| --- | --- |
| `ExperienceType` | 从原生类名取得 `LyraExperienceDefinition` |
| `HasOption` | 日常点运行没有额外指定 Experience，跳过 |
| `TypedWorldSettings` | 地图可选择默认体验。没有填或世界设置类型不匹配时继续 |
| `IsValid` 和 `GetPrimaryAssetPath` | 没有有效候选，或候选没有登记时选项目默认值 |
| `OnMatchAssignmentGiven` | 传入标识和来源 `Default` |

```text
资产类型 LyraExperienceDefinition
  + 蓝图名 B_LyraDefaultExperience
  → LyraExperienceDefinition:B_LyraDefaultExperience
```

**为什么末尾出现了固定的名字？** 它是与[原版第 160 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L160)相同的后备体验。常用的角色选择在数据里。以后要换默认身体，可以改数据，不用改生成方法。

这里按原版相对顺序保留地图选项、世界设置、默认体验。原版另有开发者设置、命令行和专用服务器分支，S02 不要求你在控制台输入任何内容。

**按文件查说明**　[LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md) · [LyraWorldSettings.cpp](../Source/LyraGame/GameModes/LyraWorldSettings.cpp.md)

---

[下一课 · 21　从哪一行跳回第 10 课的 SetCurrentExperience？](./21_把体验交给组件_OnMatchAssignmentGiven.md)
