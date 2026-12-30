# S02 第 14 课 · 谁创建体验管理组件？场上两名玩家要创建两份吗？

[上一课 · 13](./13_早到和晚到_CallOrRegister.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 15](./15_玩家自己的配置_LyraPlayerState.md)

[手写目录关系图 · GameModes 的 7 个文件怎么连起来？](../答疑/14_GameModes手写目录_7个文件怎么连起来.md)

[先看竞速地图的开局图 · 体验管理组件是什么，在哪一步开始工作？](../答疑/14_体验管理组件是什么_在哪一步开始工作.md)

**这一步**　新建 `GameModes/LyraGameState.h` 和 `LyraGameState.cpp`。

管理组件已经写好，但还缺一个拥有者。放在每个 Pawn 身上会重复创建，而且开始选角色时还没有 Pawn。于是把它挂在先创建、由本局共享的 GameState 上。

## 写头文件

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "ModularGameState.h"
#include "LyraGameState.generated.h"

// 体验管理组件挂在每局共享的游戏状态上。
class ULyraExperienceManagerComponent;

// 由游戏模式指定，服务端和客户端都能访问这一局的游戏状态。
UCLASS()
class LYRAGAME_API ALyraGameState : public AModularGameStateBase
{
    GENERATED_BODY()

public:
    // 引擎提供初始化器，创建这局游戏唯一的体验管理组件。
    ALyraGameState(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

private:
    // 当前游戏状态拥有的默认子对象，游戏模式和玩家状态按类型找到它。
    UPROPERTY()
    TObjectPtr<ULyraExperienceManagerComponent> ExperienceManagerComponent;
};
```

## 写实现文件

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraGameState.h"
#include "LyraExperienceManagerComponent.h"

// 每个 GameState 各自创建组件，不在玩家身上重复加载体验。
ALyraGameState::ALyraGameState(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    ExperienceManagerComponent = CreateDefaultSubobject<ULyraExperienceManagerComponent>(TEXT("ExperienceManagerComponent"));
}
```

```text
UE 使用 GameStateClass 生成一个 ALyraGameState
                 ↓ 构造时只创建一次
         ExperienceManagerComponent
           ↑                    ↑
   GameMode 查到它        玩家 A 的 PlayerState 也查到它
```

`CreateDefaultSubobject` 的模板参数指定组件类型，字符串是该默认子对象的名字，返回值交给成员保存。[原版第 32 行](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameState.cpp#L32)也在这里创建。`private` 只限制外面直接读这个成员，外部仍然可以用 `FindComponentByClass` 在这个 Actor 身上查找。

如果你想找“谁 new 了 GameState”，先看 [UE 的 GameModeBase.cpp 第 132 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L132)。下一课先为玩家准备自己的状态，然后再告诉 UE 应该生成哪个 GameState 类。

**按文件查说明**　[LyraGameState.h](../Source/LyraGame/GameModes/LyraGameState.h.md) · [LyraGameState.cpp](../Source/LyraGame/GameModes/LyraGameState.cpp.md) · [LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)

---

[下一课 · 15　同一局里，怎么给每名玩家单独记住一份配置？](./15_玩家自己的配置_LyraPlayerState.md)
