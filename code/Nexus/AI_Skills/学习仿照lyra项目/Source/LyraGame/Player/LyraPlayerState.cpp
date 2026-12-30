// 版权归 Epic Games 所有，保留所有权利。
#include "LyraPlayerState.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameModes/LyraExperienceManagerComponent.h"
#include "GameModes/LyraGameMode.h"
#include "Net/UnrealNetwork.h"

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

// 只有游戏世界的服务端或单机负责选择玩家数据。
void ALyraPlayerState::PostInitializeComponents()
{
    Super::PostInitializeComponents();

    // 编辑器预览世界没有这一局的游戏模式。
    UWorld* World = GetWorld();
    if (World && World->IsGameWorld() && World->GetNetMode() != NM_Client)
    {
        // 与游戏模式订阅同一个 GameState 上的体验组件。
        AGameStateBase* GameState = World->GetGameState();
        // 在使用其他游戏模式的关卡里，可能没有这个组件。
        if (ULyraExperienceManagerComponent* ExperienceComponent = GameState ? GameState->FindComponentByClass<ULyraExperienceManagerComponent>() : nullptr)
        {
            ExperienceComponent->CallOrRegister_OnExperienceLoaded(
                FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
        }
    }
}

// 通知只表示体验已可用，最终选哪份配置仍由游戏模式统一决定。
void ALyraPlayerState::OnExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience)
{
    if (ALyraGameMode* LyraGameMode = GetWorld()->GetAuthGameMode<ALyraGameMode>())
    {
        SetPawnData(LyraGameMode->GetPawnDataForController(GetOwningController()));
    }
}