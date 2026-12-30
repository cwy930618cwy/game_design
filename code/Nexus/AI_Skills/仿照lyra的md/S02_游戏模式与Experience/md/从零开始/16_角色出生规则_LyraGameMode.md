# S02 第 16 课 · 为什么填了四个类名，仍然没看到生成角色？

[上一课 · 15](./15_玩家自己的配置_LyraPlayerState.md) · [S02 目录](../00_从体验到角色出生.md) · [下一课 · 17](./17_游戏模式订阅就绪通知_InitGameState.md)

**这一步**　新建 `GameModes/LyraGameMode.h` 和 `.cpp`。只先理解构造函数里的四行。

先想象一张空地图。引擎需要知道该创建哪种游戏状态、控制器、玩家状态、默认角色。游戏模式的构造函数把这些类型先填好。

## 一次写齐头文件的方法声明

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "ModularGameMode.h"
#include "LyraGameMode.generated.h"

// 体验就绪时交给本游戏模式的配置。
class ULyraExperienceDefinition;
// 玩家状态或本局体验提供的角色数据。
class ULyraPawnData;

// 仅在服务端或单机运行，负责选择本局体验并安排玩家出生。
UCLASS(Config=Game)
class LYRAGAME_API ALyraGameMode : public AModularGameModeBase
{
    GENERATED_BODY()

public:
    // 引擎提供对象初始化器，指定本项目的状态、控制器和角色类型。
    ALyraGameMode(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    // 传入要生成角色的控制器，返回玩家专属配置或默认配置。未就绪时可能为空。
    UFUNCTION(BlueprintCallable, Category="Lyra|Pawn")
    const ULyraPawnData* GetPawnDataForController(const AController* InController) const;

    // 引擎传入地图名、启动选项，ErrorMessage 接收出错原因。无返回值。
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

    // 引擎创建 GameState 后订阅体验就绪通知。无参数，无返回值。
    virtual void InitGameState() override;

    // 引擎传入新玩家 NewPlayer，体验就绪后才允许正常出生。无返回值。
    virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;

    // 传入控制器，返回角色配置指定的 Pawn 类或父类的后备类型。
    virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

    // 传入控制器 NewPlayer 和出生变换 SpawnTransform，返回新 Pawn，生成失败时返回空。
    virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;

protected:
    // 下一次计时器调度时选择本局体验。无参数，无返回值。
    void HandleMatchAssignmentIfNotExpectingOne();

    // 接收选中的标识 ExperienceId 和选择来源 ExperienceIdSource，交给体验组件。无返回值。
    void OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource);

    // 体验组件传入本局体验 CurrentExperience，安排已加入且尚无 Pawn 的玩家出生。无返回值。
    void OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience);

    // 无入参，返回本局体验是否已就绪。
    bool IsExperienceLoaded() const;
};
```

`public` 里的重写方法是 UE 已经定义好的入口。`protected` 里是游戏模式自己用来安排选择和回调的方法。后面实现时，头文件中的 `override` 不写到 `.cpp` 里。

## 实现文件先写到构造函数结束

```cpp
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraGameMode.h"
#include "Character/LyraCharacter.h"
#include "Character/LyraPawnData.h"
#include "Character/LyraPawnExtensionComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "LyraExperienceDefinition.h"
#include "LyraExperienceManagerComponent.h"
#include "LyraGameState.h"
#include "LyraWorldSettings.h"
#include "Player/LyraPlayerController.h"
#include "Player/LyraPlayerState.h"
#include "System/LyraAssetManager.h"
#include "TimerManager.h"

// 填写类型。对象的创建与控制器的接管仍由 UE 负责。
ALyraGameMode::ALyraGameMode(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    GameStateClass = ALyraGameState::StaticClass();
    PlayerControllerClass = ALyraPlayerController::StaticClass();
    PlayerStateClass = ALyraPlayerState::StaticClass();
    DefaultPawnClass = ALyraCharacter::StaticClass();
}
```

| 写进去的类型 | 谁在之后读取 |
| --- | --- |
| `GameStateClass` | [UE 第 132 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L132) 用它创建本局状态 |
| `PlayerControllerClass` | [UE 第 748 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/GameModeBase.cpp#L748) 把这个类型传给控制器创建入口 |
| `PlayerStateClass` | 引擎初始化玩家身份时使用，和控制器分开保存 |
| `DefaultPawnClass` | 没选到更具体的 PawnClass 时作为后备 |

`StaticClass()` 返回的是类信息。四行里没有一行调用 `SpawnActor`。默认值是 `ALyraCharacter`，实际出生可以是 `B_SimpleHeroPawn`，因为[第 26 课](./26_拿到要生成的类_GetDefaultPawnClassForController.md)还会按玩家和体验再选一次。

[原版构造函数](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/GameModes/LyraGameMode.cpp#L33)还设置了会话、回放和 HUD 类型。这里先接通这四个入口。

**按文件查说明**　[LyraGameMode.h](../Source/LyraGame/GameModes/LyraGameMode.h.md) · [LyraGameMode.cpp](../Source/LyraGame/GameModes/LyraGameMode.cpp.md)

---

[下一课 · 17　GameState 哪一步被创建，谁把回调交给它？](./17_游戏模式订阅就绪通知_InitGameState.md)
