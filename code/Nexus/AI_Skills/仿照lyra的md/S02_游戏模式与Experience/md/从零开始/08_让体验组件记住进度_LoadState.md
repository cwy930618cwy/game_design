# S02 第 08 课 · 选中了体验，和加载完成有什么区别？

[上一课 · 07](./07_先定义就绪通知_FOnLyraExperienceLoaded.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 09](./09_谁把体验同步给客户端_CurrentExperience.md)

**这一步**　接着第 7 课枚举的 `};` 往下写，补完同一个头文件。

你只要先看懂最下面三个成员。上半部分的方法声明当作一份清单，第 9～13 课会逐个实现。

## 先把这部分追加到头文件

```cpp
// 管理一次开局。服务端选体验，各端分别加载自己需要的资源。
UCLASS()
class LYRAGAME_API ULyraExperienceManagerComponent final : public UGameStateComponent
{
    GENERATED_BODY()

public:
    // 由游戏状态创建，ObjectInitializer 来自引擎。
    ULyraExperienceManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    // 游戏模式传入选定的主资产标识，首次设置时开始加载。无返回值。
    void SetCurrentExperience(FPrimaryAssetId ExperienceId);

    // 调用方传入一个回调，已就绪时立即执行，否则保存到加载完成。无返回值。
    void CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate&& Delegate);

    // 仅在已经就绪时调用。无入参，返回本局体验的只读指针。
    const ULyraExperienceDefinition* GetCurrentExperienceChecked() const;

    // 无入参，返回本机是否已经完成这局体验的加载。
    bool IsExperienceLoaded() const;

private:
    // 客户端收到当前体验后启动本地加载。无参数，无返回值。
    UFUNCTION()
    void OnRep_CurrentExperience();

    // 服务端设置后或客户端收到同步后请求资源。无参数，无返回值。
    void StartExperienceLoad();

    // 资源就绪后进入完成流程。无参数，无返回值。
    void OnExperienceLoadComplete();

    // 标记就绪并通知等待者。无参数，无返回值。
    void OnExperienceFullLoadCompleted();

    // 从服务端同步体验蓝图的默认对象。各端单独记录自己的加载进度。
    UPROPERTY(ReplicatedUsing=OnRep_CurrentExperience)
    TObjectPtr<const ULyraExperienceDefinition> CurrentExperience;

    // 新一局从未加载开始。
    ELyraExperienceLoadState LoadState = ELyraExperienceLoadState::Unloaded;

    // 保存体验就绪前登记的一次性通知。
    FOnLyraExperienceLoaded OnExperienceLoaded;
};
```

| 成员 | 开局前 | 已选中，还没加载完 | 就绪后 |
| --- | --- | --- | --- |
| `CurrentExperience` | 空 | 指向默认体验的类默认对象 | 仍是该对象 |
| `LoadState` | Unloaded | Loading | Loaded |
| `OnExperienceLoaded` | 可以开始登记 | 继续接受登记 | 广播本批回调后清空 |

## 再写实现文件开头

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraExperienceManagerComponent.h"
#include "Engine/StreamableManager.h"
#include "Engine/World.h"
#include "GameFeaturesSubsystemSettings.h"
#include "LyraExperienceDefinition.h"
#include "Net/UnrealNetwork.h"
#include "System/LyraAssetManager.h"

// 允许组件随所属的 GameState 复制。
ULyraExperienceManagerComponent::ULyraExperienceManagerComponent(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    SetIsReplicatedByDefault(true);
}
```

`ObjectInitializer` 来自 UE。`SetIsReplicatedByDefault(true)` 允许该组件跟随所属的 GameState 复制。它只开启组件参与复制的能力。具体传哪个值，下一课通过属性和清单决定。

**记住这里的进度属于这一局。** S01 的 `PawnExtension` 和 `Hero` 各自拥有四阶段进度。一局能先进入 Loaded，然后才生成第一名玩家的 Pawn，两套状态并不冲突。

**按文件查说明**　[LyraExperienceManagerComponent.h](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.h.md) · [LyraExperienceManagerComponent.cpp](../Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp.md)

---

[下一课 · 09　服务器选一次，客户端从哪里知道？](./09_谁把体验同步给客户端_CurrentExperience.md)
