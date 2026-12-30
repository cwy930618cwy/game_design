# S02 第 03 课 · 控制器和被控制的角色，能分开看吗？

[上一课 · 02](./02_补齐模块化父类_Plugins.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 04](./04_配置放在哪_LyraExperienceDefinition.md)

**这一步**　在 `Source/LyraGame/Player` 新建 `LyraPlayerController.h` 和 `LyraPlayerController.cpp`。

玩家 A 的角色倒下了，过一会儿又生成一个角色。**换的是 Pawn，玩家仍可以用原来的控制器去接管下一个 Pawn。** 因此这里先把玩家身份和身体分开。

## 先写完整头文件

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "CommonPlayerController.h"
#include "LyraPlayerController.generated.h"

// 每个控制器关联自己的玩家状态。
class ALyraPlayerState;

// 本地玩家通过这个控制器接管游戏模式生成的角色。
UCLASS(Config=Game)
class LYRAGAME_API ALyraPlayerController : public ACommonPlayerController
{
    GENERATED_BODY()

public:
    // 引擎创建控制器时提供初始化器。
    ALyraPlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    // 无入参，返回当前控制器的玩家状态，尚未关联时允许为空。
    ALyraPlayerState* GetLyraPlayerState() const;
};
```

`class ALyraPlayerState;` 只告诉编译器有这个类型。这里返回的是指针，先知道类型名字就够了。现在就为第 15 课预留同目录的 `LyraPlayerState.h` 和 `.cpp`，到那时再填内容。

## 再写实现

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraPlayerController.h"
#include "LyraPlayerState.h"

// 由父类保留接管、创建输入组件和控制权变化的标准流程。
ALyraPlayerController::ALyraPlayerController(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
}

// 返回游戏模式指定的玩家状态类型。
ALyraPlayerState* ALyraPlayerController::GetLyraPlayerState() const
{
    return CastChecked<ALyraPlayerState>(PlayerState, ECastCheckedType::NullAllowed);
}
```

- 第一处 `Super(ObjectInitializer)` 将 UE 传来的初始化器交给父类。构造函数没有返回值。
- `PlayerState` 是控制器从父类继承的成员。`GetLyraPlayerState()` 无参数，读取它并返回项目所需类型，`NullAllowed` 允许尚未配对时结果为空。
- 这是给调用者用的查询方法。实际生成流程的 GameMode 接收更通用的 `AController*`，会用 `GetPlayerState<ALyraPlayerState>()` 读取同一份关联数据。

```text
玩家 A 的控制器 ── PlayerState ──→ A 的玩家状态
       │
       └─ GetPawn() ──→ 出生以前可能为空，接管后指向角色 A
```

[原版查询方法](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Player/LyraPlayerController.cpp#L144) 也只读一次成员。等[第 16 课](./16_角色出生规则_LyraGameMode.md)把这个控制器类填进游戏模式，引擎才知道创建它。本阶段分段练习存在前后引用，完成第 27 课再看整套源码。

**按文件查说明**　[LyraPlayerController.h](../Source/LyraGame/Player/LyraPlayerController.h.md) · [LyraPlayerController.cpp](../Source/LyraGame/Player/LyraPlayerController.cpp.md)

---

[下一课 · 04　一个体验蓝图，怎么告诉游戏模式该用哪份数据？](./04_配置放在哪_LyraExperienceDefinition.md)
