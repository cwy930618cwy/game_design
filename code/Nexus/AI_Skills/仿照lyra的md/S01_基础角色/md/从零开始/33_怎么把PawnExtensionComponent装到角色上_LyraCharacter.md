# 第 33 课 · 怎么把 PawnExtensionComponent 装到角色上？

[上一课 · 角色数据存在哪儿？](32_角色把SimplePawnData存在哪儿_LyraPawnExtensionComponent.h.md) · [学习目录](../../../00_学习目录.md) · [角色头文件](../Source/LyraGame/Character/LyraCharacter.h.md) · [角色构造函数](../Source/LyraGame/Character/LyraCharacter.cpp.md)

第 32 课写好了一个能保存 `PawnData` 的组件。**今天让 `ALyraCharacter` 在构造时创建它。** 以后从这个角色派生的蓝图都会继承这个组件。

```text
ALyraCharacter
├── PawnExtComponent  → 本角色的扩展组件   ← 今天加这个
│                       └── Pawn Data  [ SimplePawnData ]  ← Nexus 蓝图里选的资产
└── CameraComponent   → 本角色的相机       ← 之前已经有了
```

今天只改手写项目里已有的两个文件。下面的行号按你动笔前的版本标注，写完一处后行号会变，接着找文中给出的代码就行。

## 1. LyraCharacter.h 里加两处

打开 [手写的 LyraCharacter.h](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.h)。

**第一处**，找到原第 13 行 `class ULyraCameraComponent;`，在它下面加这两行。

```cpp
// 前置声明。角色要保存一个指向扩展组件的指针。
class ULyraPawnExtensionComponent;
```

**第二处**，找到文件底部的 `private:`。在它下面、原来相机的注释上面，插入下面这段。保留原来的相机成员。

```cpp
    // 保存这个角色自己的扩展组件。构造函数负责创建它，蓝图可以读取这个引用。
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Lyra|Character", Meta=(AllowPrivateAccess="true"))
    TObjectPtr<ULyraPawnExtensionComponent> PawnExtComponent;
```

这里先给角色加了一个名叫 `PawnExtComponent` 的成员变量。接下来给它赋值。

## 2. LyraCharacter.cpp 里加两处

打开 [手写的 LyraCharacter.cpp](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraCharacter.cpp)。

**第三处**，找到文件顶部的 `#include "Camera/LyraCameraComponent.h"`，在下面加上第 32 课的头文件。

```cpp
// 引入扩展组件的完整定义，构造函数创建组件时要用到它。
#include "Character/LyraPawnExtensionComponent.h"
```

**第四处**，在构造函数里找到 `LyraMoveComp->SetCrouchedHalfHeight(65.0f);`。紧接着写下面这句。这就是 [原版 LyraCharacter.cpp 第 64 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L64)。

```cpp
    // 给当前角色创建扩展组件。传入子对象名，返回组件指针，保存到 PawnExtComponent。
    PawnExtComponent = CreateDefaultSubobject<ULyraPawnExtensionComponent>(TEXT("PawnExtensionComponent"));
```

**把已有的相机代码移到这句下面。** 你现在创建相机、设置相机位置的两句在 `CrouchedEyeHeight = 50.0f;` 后面。把它们连同注释一起剪切过来，只保留一份。原注释里的“头文件第 30 行”已经过时，直接写“保存到 CameraComponent”即可。

整理后的顺序如下。这里只对照位置，代码已经写过了。

```text
设置蹲伏半高       SetCrouchedHalfHeight(65.0f)
创建扩展组件       PawnExtComponent = CreateDefaultSubobject<...>
创建相机           CameraComponent = CreateDefaultSubobject<...>
设置相机位置       CameraComponent->SetRelativeLocation(...)
设置角色转向       bUseControllerRotationPitch、Yaw、Roll
设置站立和蹲伏眼高  BaseEyeHeight、CrouchedEyeHeight
```

保存两个文件，手写部分就完成了。这个顺序和 [Nexus 的 S01 构造函数第 48～60 行](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L48) 一致。

## 3. 创建组件时，为什么出现三个相似的名字？

| 这句代码中的名字 | 它回答的问题 |
| --- | --- |
| `<ULyraPawnExtensionComponent>` | 创建哪种组件？就是你在[第 32 课](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L20)写的类。 |
| `TEXT("PawnExtensionComponent")` | 给当前角色里的这个默认子对象取什么名字？UE 用这个名字标识它。 |
| `PawnExtComponent =` | 创建完成后，返回的指针存到哪里？存到你在 `private:` 下声明的成员里。 |

**那 `SimplePawnData` 是在哪一步传进去的？** 创建组件时只传了子对象名。资产由组件里的 [PawnData 字段](../../../../学习仿照lyra项目/Source/LyraGame/Character/LyraPawnExtensionComponent.h#L38) 引用。Nexus 的 S01 蓝图已经给这个字段选好了值。

想对照一下，打开完整 Nexus 工程里的 [B_Hero_Default](../Content/Characters/Heroes/B_Hero_Default.uasset.md)，在左侧「组件」树里选中 **PawnExtensionComponent**，右侧「详情」搜索 **Pawn Data**。看到 `SimplePawnData` 就对上了。这里只看现有组件，不用点「添加组件」。

如果关卡里有两个这样的角色，它们各自拥有一个扩展组件，两个组件可以引用同一份资产。

```text
角色 A → A 的 PawnExtensionComponent → PawnData ──┐
                                                 ├─→ SimplePawnData
角色 B → B 的 PawnExtensionComponent → PawnData ──┘
```

<details>
<summary>回到原版 Lyra，按什么顺序看源码？</summary>

1. [LyraCharacter.h 第 26 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L26) 前置声明组件类，[第 194～195 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.h#L194) 声明私有成员。`VisibleAnywhere` 让这个引用可见，`BlueprintReadOnly` 允许蓝图读取，`AllowPrivateAccess` 允许私有成员按这个设置暴露给蓝图。
2. [LyraCharacter.cpp 第 8 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L8) 引入定义，[第 64 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraCharacter.cpp#L64) 创建扩展组件。原版随后还有技能系统回调和生命组件。S01 先保留扩展组件和相机。
3. [UE 5.6 的 Object.h 第 150～153 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/CoreUObject/Public/UObject/Object.h#L150) 定义这个版本的 `CreateDefaultSubobject`。`SubobjectName` 是子对象名，第二个入参 `bTransient` 默认是 `false`。没有出参，返回所创建的组件指针。
4. 原版生成角色时，[LyraGameMode.cpp 第 356～360 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L356) 找到已有的扩展组件，再调用 `SetPawnData` 赋值。本课只做创建组件这一步。

</details>

下一步看 `FindPawnExtensionComponent`。如果英雄组件手里只有当前角色，它怎么找到今天创建的这个组件？

[下一课 · 英雄组件怎么找到角色身上的扩展组件？](34_英雄组件怎么找到角色身上的扩展组件_FindPawnExtensionComponent.md)
