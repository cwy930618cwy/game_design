# 第 32 课 · 角色把 SimplePawnData 存在哪儿？

[上一课 · 角色用哪份输入配置？](31_角色用哪份输入配置_LyraPawnData.h.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/Character/LyraPawnExtensionComponent.h.md)

上次你打开 `SimplePawnData`，看到了 `InputData_Hero`。今天往上找一层。**在 Nexus 里，`B_Hero_Default` 身上的 `PawnExtensionComponent` 有一个叫 `Pawn Data` 的格子，里面选的就是 `SimplePawnData`。**

## 1. 先看这个格子在哪

在完整的 `Nexus.uproject` 里操作，只看现有设置。

1. 按 **Ctrl + 空格**，进入 **内容 → Characters → Heroes**，双击 [B_Hero_Default](../Content/Characters/Heroes/B_Hero_Default.uasset.md)。
2. 在左侧「组件」树里选中 **PawnExtensionComponent**。如果只看到简化的蓝图界面，先点「打开完整蓝图编辑器」。
3. 在右侧「详情」搜索 **Pawn Data**，看这个格子里选了谁。
4. 点格子旁的放大镜，再双击定位到的 `SimplePawnData`。你就回到了第 31 课的两个格子。

```text
B_Hero_Default
└── PawnExtensionComponent
    └── Pawn Data  [ SimplePawnData ]        ← 第 32 课，角色选哪份数据
                          │
                          ├── Pawn Class    [ Character_Default ]
                          └── Input Config  [ InputData_Hero    ]  ← 第 31 课
```

如果这里让你填 **Pawn Data**，就选 **SimplePawnData**。要找 `InputData_Hero`，再打开 `SimplePawnData` 看里面的 **Input Config**。

## 2. 手写一个头文件

回到 Rider，右键手写项目的 [Source/LyraGame/Character](../../../../学习仿照lyra项目/Source/LyraGame/Character/) → 新建文件 → 输入 `LyraPawnExtensionComponent.h`。放在你上一课写的 `LyraPawnData.h` 旁边。

这次只写一个变量 `PawnData` 和一个读它的方法 `GetPawnData()`。下面是这一步的完整内容。

```cpp
// 版权归 Epic Games 所有，保留所有权利。

// 避免重复包含这个头文件。
#pragma once

// 引入 Lyra 使用的初始化状态接口。后续再写各个阶段的逻辑。
#include "Components/GameFrameworkInitStateInterface.h"

// 引入专门给 Pawn 使用的组件父类。
#include "Components/PawnComponent.h"

// 引入上一课写的角色数据类型 ULyraPawnData。
#include "Character/LyraPawnData.h"

// UE 生成的头文件，放在本文件所有 #include 的最后。
#include "LyraPawnExtensionComponent.generated.h"

// 角色扩展组件。每个角色通过自己的组件保存一份角色数据的引用。
UCLASS(BlueprintType)
class LYRAGAME_API ULyraPawnExtensionComponent : public UPawnComponent, public IGameFrameworkInitStateInterface
{
    // 接入 UE 为这个类生成的代码。
    GENERATED_BODY()

public:
    // 英雄组件通过这个方法读取角色数据。T 是调用者想要的数据类型。
    // 无函数入参、无出参。返回只读指针，没选数据或类型不匹配时返回 nullptr。
    template<class T>
    const T* GetPawnData() const
    {
        // 按调用者指定的类型，返回下面保存的那份数据。
        return Cast<T>(PawnData);
    }

protected:
    // 详情面板里的 Pawn Data。Nexus 的 B_Hero_Default 在这里选了 SimplePawnData。
    UPROPERTY(EditAnywhere, Category="Lyra|Pawn")
    TObjectPtr<const ULyraPawnData> PawnData;
};
```

**手写到这里就停。** 今天先定义组件。手写项目里的 `LyraCharacter` 还没创建它，所以先用完整 Nexus 工程看上面的格子。

## 3. 谁来读这个格子？

假设英雄组件已经找到了当前角色的扩展组件，保存在 `PawnExtComp` 里。对照 [原版 LyraHeroComponent.cpp 第 246～250 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L246)，只看取值的两步。下面不用抄。

```cpp
// 第一步。读扩展组件上的 Pawn Data。用刚才的 Nexus 例子，拿到 SimplePawnData。
const ULyraPawnData* PawnData = PawnExtComp->GetPawnData<ULyraPawnData>();

// 第二步。读 SimplePawnData 里的 Input Config，拿到 InputData_Hero。
const ULyraInputConfig* InputConfig = PawnData->InputConfig;
```

把第一行拆开读。

| 写法 | 在这个例子里是什么意思 |
| --- | --- |
| `PawnExtComp->` | 去当前角色身上的扩展组件里找 |
| `GetPawnData` | 读取组件已经保存的 `PawnData` |
| `<ULyraPawnData>` | 把方法里的 `T` 换成第 31 课写的类型 `ULyraPawnData` |
| `()` | 不用传资产名，组件的格子里已经选好了 |
| 左边的 `PawnData` | 英雄组件用这个局部变量接住返回值，和组件里的字段指向同一份资产 |

所以 `Cast<T>(PawnData)` 只检查已有对象能否按这个类型读取。它不会搜索资产，也不会复制或新建一份 `SimplePawnData`。

<details>
<summary>原版 Lyra 也在蓝图默认值里选 SimplePawnData 吗？</summary>

- **Nexus 的 S01 示例**使用 [EditAnywhere](../../../../../Source/LyraGame/Character/LyraPawnExtensionComponent.h#L61)，允许在 `B_Hero_Default` 的组件默认值里选择 `SimplePawnData`。子蓝图可以继承这份设置。上面的练习沿用这个入口。
- **原版 Lyra** 的 [PawnData 字段](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L98) 用 `EditInstanceOnly`，可以在已放进关卡的实例上设置。由游戏模式生成角色时，[LyraGameMode.cpp 第 356～360 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L356) 找到扩展组件，调用 `SetPawnData`。[第 93 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.cpp#L93) 执行 `PawnData = InPawnData;`。
- 两边都通过 [GetPawnData 第 51～52 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L51) 这种写法读取配置。完整版本还有网络同步和初始化流程，本课先省去 `ReplicatedUsing` 和 `OnRep_PawnData`，等写对应实现时再加。
- [UPawnComponent](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/PawnComponent.h#L17) 和 [IGameFrameworkInitStateInterface](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L23) 都来自 `ModularGameplay`。你在 [LyraGame.Build.cs 第 20 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L20) 已经引入了它。

</details>

下一步看 [原版 LyraCharacter.cpp 第 64 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L64)，把这个组件装到角色身上。

[下一课 · 怎么把 PawnExtensionComponent 装到角色上？](33_怎么把PawnExtensionComponent装到角色上_LyraCharacter.md)
