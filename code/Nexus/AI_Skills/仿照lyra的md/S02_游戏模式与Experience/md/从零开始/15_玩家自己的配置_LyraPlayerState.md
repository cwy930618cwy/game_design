# S02 第 15 课 · 同一局里，怎么给每名玩家单独记住一份配置？

[上一课 · 14](./14_整局共用一个组件_LyraGameState.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 16](./16_角色出生规则_LyraGameMode.md)

**这一步**　回到第 3 课预留的 `Player/LyraPlayerState.h` 与 `.cpp`。先写数据的保存和读取。

你已经见过扩展组件里的 `PawnData`，为什么这里还有一份？想象玩家 A 更换了身体。原来的 Pawn 被销毁，身上的扩展组件也会离场。玩家状态可以继续保存选择，让下一次生成还能拿到它。

## 先写完整头文件

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "ModularPlayerState.h"
#include "Character/LyraPawnData.h"
#include "LyraPlayerState.generated.h"

// 就绪通知携带的本局体验。
class ULyraExperienceDefinition;

// 保存这名玩家选定的配置。更换角色实例后仍能再次读取。
UCLASS()
class LYRAGAME_API ALyraPlayerState : public AModularPlayerState
{
    GENERATED_BODY()

public:
    // 引擎初始化完玩家状态的组件后注册就绪回调。无参数，无返回值。
    virtual void PostInitializeComponents() override;

    // 调用者通过 T 指定数据类型。无入参，尚未设置或类型不匹配时返回空。
    template<class T>
    const T* GetPawnData() const { return Cast<T>(PawnData); }

    // 服务端传入这位玩家的配置 InPawnData，同一玩家只接受首次有效配置。无返回值。
    void SetPawnData(const ULyraPawnData* InPawnData);

private:
    // 体验组件传入已加载的 CurrentExperience，玩家向当前游戏模式查询自己的配置。无返回值。
    void OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience);

    // 服务端选择的角色配置，随玩家状态复制给客户端。
    UPROPERTY(Replicated)
    TObjectPtr<const ULyraPawnData> PawnData;
};
```

`GetPawnData<ULyraPawnData>()` 没有普通入参，尖括号里写想取得的类型。指针为空或类型不符合就返回空。`PostInitializeComponents` 和 `OnExperienceLoaded` 先声明，第 18、25 课再分别实现。

## 实现文件先写包含区和最后两个方法

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraPlayerState.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameModes/LyraExperienceManagerComponent.h"
#include "GameModes/LyraGameMode.h"
#include "Net/UnrealNetwork.h"
```

```cpp
// 玩家数据独立于某一次生成的 Pawn，第一次赋值后请求同步。
void ALyraPlayerState::SetPawnData(const ULyraPawnData* InPawnData)
{
    if (HasAuthority() && InPawnData && !PawnData)
    {
        PawnData = InPawnData;
        ForceNetUpdate();
    }
}

// UE 传入可写清单 OutLifetimeProps，将玩家的配置引用加入复制清单。无返回值。
void ALyraPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ThisClass, PawnData);
}
```

| 读到的名字 | 来自哪里 |
| --- | --- |
| `InPawnData` | 调用者交来的数据，第 25 课从 GameMode 取得 |
| `PawnData` | 玩家状态自己的成员，原来没有值才保存 |
| `OutLifetimeProps` | UE 提供的可写复制清单，不需要你创建 |

`HasAuthority()` 限制由单机或服务端写入。`ForceNetUpdate()` 请求尽快同步。原版[第 185 行以后](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Player/LyraPlayerState.cpp#L185)还会授予技能，本节只保留保存与复制引用。

**两份引用可以指向同一份资产。** 更换角色时不必复制整份配置。后面还要分别把数据传给玩家状态和角色扩展，两处方法都叫 `SetPawnData`。

**按文件查说明**　[LyraPlayerState.h](../Source/LyraGame/Player/LyraPlayerState.h.md) · [LyraPlayerState.cpp](../Source/LyraGame/Player/LyraPlayerState.cpp.md)

---

[下一课 · 16　为什么填了四个类名，仍然没看到生成角色？](./16_角色出生规则_LyraGameMode.md)
