# S02 第 05 课 · 为什么只拿到一个名字，UE 就能查到蓝图？

[上一课 · 04](./04_配置放在哪_LyraExperienceDefinition.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 06](./06_每张地图选什么_LyraWorldSettings.md)

**这一步**　在 `Source/LyraGame/System` 里新建 `LyraAssetManager.h` 和 `LyraAssetManager.cpp`。

**本课的两个方法用途不同。** 第一个取到全局管理器，第二个只在没有玩家配置、体验也没有默认配置时才取后备数据。

## 头文件

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Engine/AssetManager.h"
#include "LyraAssetManager.generated.h"

// 角色配置的具体字段只在实现文件中使用。
class ULyraPawnData;

// 引擎按 DefaultEngine.ini 创建这个全局资产管理器。
UCLASS(Config=Game)
class LYRAGAME_API ULyraAssetManager : public UAssetManager
{
    GENERATED_BODY()

public:
    // 游戏模式和体验组件调用。无入参，返回引擎持有的管理器引用。
    static ULyraAssetManager& Get();

    // 当体验没有指定角色时调用。无入参，返回项目的后备配置或空指针。
    const ULyraPawnData* GetDefaultPawnData() const;

private:
    // 从 DefaultGame.ini 读取后备角色数据的软引用。
    UPROPERTY(Config)
    TSoftObjectPtr<ULyraPawnData> DefaultPawnData;
};
```

`static` 让调用者可以写 `ULyraAssetManager::Get()`。`UPROPERTY(Config)` 配合 `Config=Game`，让引擎从 `DefaultGame.ini` 读取这个属性的值。它是项目的后备配置，和第 4 课的同名字段分属两个类。

## 实现文件

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraAssetManager.h"
#include "Character/LyraPawnData.h"

// 复用 UE 创建的唯一资产管理器，配置中的管理器类型必须与这里一致。
ULyraAssetManager& ULyraAssetManager::Get()
{
    return *CastChecked<ULyraAssetManager>(&UAssetManager::Get());
}

// 仅在需要后备配置时取出软引用指向的资产。
const ULyraPawnData* ULyraAssetManager::GetDefaultPawnData() const
{
    return DefaultPawnData.LoadSynchronous();
}
```

| 方法 | 入参 | 结果交给谁 |
| --- | --- | --- |
| `Get()` | 无 | 返回 UE 已经创建的管理器引用。后面用它查路径 |
| `GetDefaultPawnData()` | 无 | 解析软引用，返回数据指针。最后一层才读它 |

```text
LyraExperienceDefinition:B_LyraDefaultExperience     主资产标识
       ↓ 管理器根据项目扫描规则查表
/Game/System/Experiences/B_LyraDefaultExperience.B_LyraDefaultExperience_C
       ↓ 第 10 课拿生成类的默认对象
DefaultPawnData
```

[原版管理器](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/System/LyraAssetManager.cpp#L40)也取得引擎单例。`CastChecked` 预期实际对象就是这个子类，所以完整工程必须配好 `AssetManagerClassName`，见[第 29 课](./29_项目识别新类型_Config.md)。这里不用自己 `NewObject` 第二个管理器。

**按文件查说明**　[LyraAssetManager.h](../Source/LyraGame/System/LyraAssetManager.h.md) · [LyraAssetManager.cpp](../Source/LyraGame/System/LyraAssetManager.cpp.md)

---

[下一课 · 06　地图有自己的玩法时，怎样读到它？](./06_每张地图选什么_LyraWorldSettings.md)
