# 第 31 课 · 角色用哪份输入配置？

[上一课 · 选默认输入组件](30_UE怎么知道要创建LyraInputComponent_DefaultInput.ini.md) · [学习目录](../../../00_学习目录.md) · [本文件速查](../Source/LyraGame/Character/LyraPawnData.h.md)

第 30 课让 UE 创建 `LyraInputComponent`。你在 [第 29 课第 28 行](../../../../学习仿照lyra项目/Source/LyraGame/Input/LyraInputComponent.h#L28) 写的 `BindNativeAction` 还要接收第一个参数 `InputConfig`。**它怎么知道该用哪份配置？**

看一眼 Nexus 里已经填好的角色数据。第二格就是答案。

```text
SimplePawnData
├── Pawn Class     [ Character_Default ]    要生成哪种角色
└── Input Config   [ InputData_Hero    ]    这名角色用哪份输入配置
```

## 1. 先在编辑器里找到这两个格子

打开完整的 `Nexus.uproject`。这一步只看现有值，不需要保存资产。

1. 按 **Ctrl + 空格**，进入 **内容 → Characters → Heroes → SimplePawnData**。
2. 双击文件夹里面同名的 **SimplePawnData**，在详情里找到 **Pawn Class** 和 **Input Config**。
3. 点 **Input Config** 右边的放大镜，内容浏览器会选中 **InputData_Hero**。
4. 双击它，展开 **Native Input Actions** 里的 **IA_Move**。这里就能看到第 27 课配过的 `IA_Move` 和 `InputTag.Move`。

```text
SimplePawnData                  InputData_Hero
└── Input Config ─────────────→ Native Input Actions
                                └── 移动这一行
                                    ├── Input Action  [ IA_Move       ]
                                    └── Input Tag     [ InputTag.Move ]
```

所以 **Input Config 选的是整份 `InputData_Hero`**。移动、鼠标视角和摇杆视角都在这份配置里，角色只需要选一次。

## 2. 回到手写项目，只新建 LyraPawnData.h

在 Rider 里找到 [Source/LyraGame/Character](../../../../学习仿照lyra项目/Source/LyraGame/Character/)，右键 `Character` → 新建文件 → 输入 `LyraPawnData.h`。和 `LyraCharacter.h` 放在一起。

```cpp
// 版权归 Epic Games 所有，保留所有权利。

// 避免重复包含这个头文件。
#pragma once

// 引入主要数据资产的父类 UPrimaryDataAsset。
#include "Engine/DataAsset.h"

// UE 生成的头文件，放在本文件所有 #include 的最后。
#include "LyraPawnData.generated.h"

// 前置声明。第一格可以选择 APawn 或它的子类。
class APawn;

// 前置声明。第二格引用第 27 课定义的输入配置资产。
class ULyraInputConfig;

// 定义角色数据资产的类型。编辑器中的显示名是 Lyra Pawn Data。
UCLASS(BlueprintType, Const, Meta=(DisplayName="Lyra Pawn Data"))
class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset
{
    // 接入 UE 为这个类生成的代码。
    GENERATED_BODY()

public:
    // 第一格。由数据资产指定要生成的 Pawn 类，例如 Character_Default。
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Lyra|Pawn")
    TSubclassOf<APawn> PawnClass;

    // 第二格。由数据资产指定输入配置，例如 InputData_Hero。
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Lyra|Input")
    TObjectPtr<ULyraInputConfig> InputConfig;
};
```

**手写到这里就停。** 这次只定义两个字段，不用新建 `.cpp`。`ULyraPawnData` 定义编辑器里有什么格子，`SimplePawnData` 是填好这两个格子的一份资产。

## 3. 为什么两个格子的写法不同？

| 你要选什么 | C++ 怎么存 | Nexus 里选的值 |
| --- | --- | --- |
| 将来用来生成角色的**类** | `TSubclassOf<APawn> PawnClass` | `Character_Default` 蓝图类 |
| 已经填好的一份**资产** | `TObjectPtr<ULyraInputConfig> InputConfig` | `InputData_Hero` 数据资产 |

例如你把 `B_Hero_Default` 拖进关卡，放进去的就是这个蓝图的实例。`SimplePawnData` 里的 `Pawn Class` 不会把场上已有的角色换成 `Character_Default`。原版 Lyra 的游戏模式在需要挑选默认生成类时才会读取这个字段。

## 4. 第二格怎么传到你写过的方法里？

看 [S01 英雄组件第 165～166 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L165)。假设英雄组件已拿到 `SimplePawnData`，下面两行只用来读。

```cpp
// 读第二格，取出 InputData_Hero。
const ULyraInputConfig* InputConfig = PawnData->InputConfig;

// 把它作为第一个参数传给第 29 课的方法，查找并绑定移动动作。
LyraIC->BindNativeAction(InputConfig, LyraGameplayTags::InputTag_Move,
    ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
```

顺着这两行往下读，你写过的几份文件就连起来了。

```text
第 31 课   PawnData->InputConfig                 取出 InputData_Hero
                 ↓
第 29 课   BindNativeAction(...)                 接收配置和移动标签
                 ↓
第 28 课   FindNativeInputActionForTag(...)      在配置里找到 IA_Move
                 ↓
回到第 29 课   BindAction(...)                   把 IA_Move 绑到 Input_Move
```

<details>
<summary>对照本机 Lyra，原版的两个格子填了什么？</summary>

原版射击模式用的是 [HeroData_ShooterGame](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Plugins/GameFeatures/ShooterCore/Content/Game/HeroData_ShooterGame.uasset)。它的 `Pawn Class` 选了 `B_Hero_ShooterMannequin`，`Input Config` 选了 `InputData_Hero`。

- [原版 LyraPawnData.h 第 35～49 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraPawnData.h#L35) 定义这两个字段。本课按 [S01 的范围](../../../../../Source/LyraGame/Character/LyraPawnData.h) 保留这两项，并沿用原版的 `APawn` 前置声明。技能和相机配置以后再加。
- [原版 LyraGameMode.cpp 第 332～342 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L332) 选择默认生成类。配置里设了 `PawnClass` 就返回它，否则走父类的默认逻辑。
- [原版 LyraHeroComponent.cpp 第 248～250 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L248) 从角色扩展组件取出 `PawnData`，再读取 `InputConfig`。
- [UE 5.6 的 DataAsset.h 第 46 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Classes/Engine/DataAsset.h#L46) 定义 `UPrimaryDataAsset`。它继承第 27 课用过的 `UDataAsset`，并支持通过主资产 ID 管理资产。

</details>

下一步再看角色身上的 `LyraPawnExtensionComponent` 怎么保存 `SimplePawnData`，让英雄组件能取到它。

[下一课 · 角色把 SimplePawnData 存在哪儿？](32_角色把SimplePawnData存在哪儿_LyraPawnExtensionComponent.h.md)
