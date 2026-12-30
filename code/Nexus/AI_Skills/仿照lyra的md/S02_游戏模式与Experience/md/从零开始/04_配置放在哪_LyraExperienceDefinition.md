# S02 第 04 课 · 一个体验蓝图，怎么告诉游戏模式该用哪份数据？

[上一课 · 03](./03_输入归谁管_LyraPlayerController.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 05](./05_找资产的人_LyraAssetManager.md)

**这一步**　新建 `Source/LyraGame/GameModes/LyraExperienceDefinition.h`。这一步只有头文件。

想让同一套出生代码支持不同角色，先把“默认选哪份数据”交给配置。类叫 `ULyraExperienceDefinition`，以后选中的那份蓝图叫 `B_LyraDefaultExperience`。

## 写完整文件

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Engine/DataAsset.h"
#include "LyraExperienceDefinition.generated.h"

// 复用 S01 中已经定义的角色数据。
class ULyraPawnData;

// 一局游戏的体验定义。每个子蓝图可以选择自己的默认角色配置。
UCLASS(BlueprintType, Const)
class LYRAGAME_API ULyraExperienceDefinition : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    // 由体验蓝图的类默认值提供，游戏模式据此选择 PawnClass。
    UPROPERTY(EditDefaultsOnly, Category=Gameplay)
    TObjectPtr<const ULyraPawnData> DefaultPawnData;
};
```

## 先分清三层

```text
B_LyraDefaultExperience       体验蓝图，打开类默认值
 └─ DefaultPawnData           格子里选 SimplePawnData
     ├─ PawnClass             填 B_SimpleHeroPawn
     └─ InputConfig           填 InputData_Hero
```

`UPrimaryDataAsset` 让资产可以用主资产标识查询。`EditDefaultsOnly` 表示这个格子填在默认值上。`TObjectPtr<const ULyraPawnData>` 保存现有配置的只读引用。类里的字段不创建角色，更不会要求你拖一个关卡实例进来。

把 [S01 的 LyraPawnData.h](../../../../../Source/LyraGame/Character/LyraPawnData.h#L18) 放在旁边读。`DefaultPawnData` 指向一份数据对象，而 `PawnClass` 指向稍后可以生成对象的类。两者填反了，编辑器的资源选择器就不会显示你要找的东西。

[Lyra 原版第 43 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraExperienceDefinition.h#L43)有同名属性。原版还存插件和动作列表，S02 只用默认角色字段。没有额外构造行为，当前无需空实现文件。

**按文件查说明**　[LyraExperienceDefinition.h](../Source/LyraGame/GameModes/LyraExperienceDefinition.h.md)

---

[下一课 · 05　为什么只拿到一个名字，UE 就能查到蓝图？](./05_找资产的人_LyraAssetManager.md)
