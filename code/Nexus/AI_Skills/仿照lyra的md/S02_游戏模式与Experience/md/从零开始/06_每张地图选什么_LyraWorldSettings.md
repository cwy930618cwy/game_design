# S02 第 06 课 · 地图有自己的玩法时，怎样读到它？

[上一课 · 05](./05_找资产的人_LyraAssetManager.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 07](./07_先定义就绪通知_FOnLyraExperienceLoaded.md)

[策划实操 · 只让 MainMap 里的英雄跑得更快，具体怎么配？](../答疑/06_策划实操_只让MainMap里的英雄跑得更快.md)

[先看图 · 第 04～06 课的地图、玩法、角色和输入配置谁选谁？](../答疑/06_地图体验角色和输入_这些配置谁选谁.md)

**这一步**　新建 `GameModes/LyraWorldSettings.h` 和 `.cpp`。从本课起源码路径相对 `Source/LyraGame`。

假设两张地图共用同一个游戏模式，其中一张想用自己的体验。它需要一个可以填写体验蓝图的格子。`ALyraWorldSettings` 提供这个入口，游戏模式负责决定要不要采用它。

## 头文件

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "GameFramework/WorldSettings.h"
#include "LyraWorldSettings.generated.h"

// 关卡只保存体验蓝图的类路径。
class ULyraExperienceDefinition;

// 让使用这个世界设置类的关卡单独指定本局体验。
UCLASS()
class LYRAGAME_API ALyraWorldSettings : public AWorldSettings
{
    GENERATED_BODY()

public:
    // 游戏模式选体验时调用。无入参，未指定或未扫描时返回无效标识。
    FPrimaryAssetId GetDefaultGameplayExperience() const;

protected:
    // 世界设置面板里选择的体验蓝图类，允许留空。
    UPROPERTY(EditDefaultsOnly, Category=GameMode)
    TSoftClassPtr<ULyraExperienceDefinition> DefaultGameplayExperience;
};
```

## 实现文件

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraWorldSettings.h"
#include "Engine/AssetManager.h"
#include "LyraExperienceDefinition.h"

// 只查扫描表，不在选择阶段提前加载整份体验。
FPrimaryAssetId ALyraWorldSettings::GetDefaultGameplayExperience() const
{
    if (DefaultGameplayExperience.IsNull())
    {
        return FPrimaryAssetId();
    }

    return UAssetManager::Get().GetPrimaryAssetIdForPath(DefaultGameplayExperience.ToSoftObjectPath());
}
```

| 条件 | 运行结果 |
| --- | --- |
| 世界设置没有选体验 | `IsNull()` 为真，返回空的 `FPrimaryAssetId` |
| 已选，扫描表也能找到 | 路径转换成标识，交给 GameMode |
| 选了但没有被扫描 | 查不到有效标识，仍可用默认体验 |

`TSoftClassPtr` 保存的是类路径，`ToSoftObjectPath()` 只取路径。`GetPrimaryAssetIdForPath` 的入参就是这个路径，返回的是一个可查表的标识。对照[原版第 18 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraWorldSettings.cpp#L18)。

**别把两种世界设置混起来。** `GameMode Override` 决定用哪套出生代码，`Default Gameplay Experience` 决定这套代码读哪份玩法配置。已存在的旧地图可能仍使用 UE 的原生世界设置，即使面板没有第二个格子，[第 20 课](./20_选择本局体验_HandleMatchAssignment.md)仍然能选中默认体验。

**按文件查说明**　[LyraWorldSettings.h](../Source/LyraGame/GameModes/LyraWorldSettings.h.md) · [LyraWorldSettings.cpp](../Source/LyraGame/GameModes/LyraWorldSettings.cpp.md)

---

[下一课 · 07　谁负责说一声“体验好了”？](./07_先定义就绪通知_FOnLyraExperienceLoaded.md)
