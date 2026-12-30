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

// 在引擎创建的游戏状态上订阅一次加载完成通知。
void ALyraGameMode::InitGameState()
{
    Super::InitGameState();

    // 游戏状态构造时就创建了这个组件，本局所有玩家共享同一个实例。
    ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
    check(ExperienceComponent);
    ExperienceComponent->CallOrRegister_OnExperienceLoaded(
        FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
}
