# 第 54 课 · Hero 和 PawnExtension 怎么挂到同一人身上？

[上一课 · 53](./53_一行映射存什么_FInputMappingContextAndPriority.md) · [学习目录](../../../00_学习目录.md) · [下一课 · 55](./55_英雄何时登记和离场_OnRegister和EndPlay.md)

**手写位置**　`Character/LyraHeroComponent.h` · `Character/LyraHeroComponent.cpp`　（相对手写项目的 [Source/LyraGame](../../../../学习仿照lyra项目/Source/LyraGame/)）

**一个角色，两个组件。** 第 33 课的 `PawnExtComponent` 由角色的构造函数创建。今天的 `ULyraHeroComponent` 在英雄蓝图的组件树中添加。这样普通角色可以复用基础角色，同时把玩家输入留给需要它的蓝图。

## 1. 一次建好这两个文件

在手写项目 `Source/LyraGame/Character` 下新建 `LyraHeroComponent.h`、`LyraHeroComponent.cpp`。以下各课会往这两个文件里补方法。先把头文件写成下面的样子。

```cpp
// 版权归 Epic Games 所有，保留所有权利。
// 防止重复包含。
#pragma once

// 与角色扩展组件使用同一套初始化接口。
#include "Components/GameFrameworkInitStateInterface.h"
// 提供 UPawnComponent 和取回 Pawn 的方法。
#include "Components/PawnComponent.h"
// 第 53 课写的映射行类型。
#include "GameFeatures/GameFeatureAction_AddInputContextMapping.h"
// 本文件的反射声明，放在包含区末尾。
#include "LyraHeroComponent.generated.h"

// 增强输入传给回调的动作值，后面按引用接收。
struct FInputActionValue;

// 允许创建子蓝图，也允许在蓝图的组件树里添加此组件。
UCLASS(Blueprintable, Meta=(BlueprintSpawnableComponent))
class LYRAGAME_API ULyraHeroComponent : public UPawnComponent, public IGameFrameworkInitStateInterface
{
    // 接入 UE 反射代码。
    GENERATED_BODY()

public:
    // UE 创建组件时提供初始化器，交给父类。
    ULyraHeroComponent(const FObjectInitializer& ObjectInitializer);

    // 登记和查询时，区分当前角色的 Hero 与 PawnExtension。
    static const FName NAME_ActorFeatureName;

    // 初始化接口调用。无入参或出参，返回本组件的功能名。
    virtual FName GetFeatureName() const override { return NAME_ActorFeatureName; }

protected:
    // 蓝图里填写的映射列表，每个元素就是第 53 课的一行。
    UPROPERTY(EditAnywhere, Category="Input")
    TArray<FInputMappingContextAndPriority> DefaultInputMappings;
};
```

## 2. 在 .cpp 写名字和构造函数

```cpp
// 版权归 Epic Games 所有，保留所有权利。
// 先引入本组件的声明。
#include "LyraHeroComponent.h"
```

```cpp
// 全部角色共用功能名，具体状态由管理器按角色分别保存。
const FName ULyraHeroComponent::NAME_ActorFeatureName("Hero");

// 将初始化器交给父类，之后只在事件到达时工作。
ULyraHeroComponent::ULyraHeroComponent(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    PrimaryComponentTick.bCanEverTick = false;
}
```

`ObjectInitializer` 由 UE 传给构造函数，没有出参和返回值。这里关闭的是 Hero 自己的 Tick。这个 `static` 名字在类里声明一次，在 `.cpp` 定义一次。即使另一名角色也叫 Hero，管理器还会看它属于哪个 Actor。

## 3. 谁把两个组件放到一起

```text
ALyraCharacter 构造函数 → 创建 PawnExtensionComponent
          ↓ 蓝图继承
Character_Default       → 带上模型和动画
          ↓ 蓝图继承
B_Hero_Default          → 在组件树添加 LyraHeroComponent
          ↓
同一个角色 A            → PawnExtension 和 Hero 都能通过 GetPawn 找到 A
```

在[主工程角色构造函数](../../../../../Source/LyraGame/Character/LyraCharacter.cpp#L51)找不到 `CreateDefaultSubobject<ULyraHeroComponent>` 很正常。保留蓝图这一个添加位置，不要再往角色构造函数塞第二个 Hero。[原版头文件的数组](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.h#L95)也叫 `DefaultInputMappings`。

**对照源码**　[Nexus · LyraHeroComponent.cpp 第 31 行](../../../../../Source/LyraGame/Character/LyraHeroComponent.cpp#L31) · [Lyra 原版第 38 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L38) · [按文件查说明](../Source/LyraGame/Character/LyraHeroComponent.cpp.md)

---

[下一课 · 55　Hero 怎样单独登记和注销？](./55_英雄何时登记和离场_OnRegister和EndPlay.md)
