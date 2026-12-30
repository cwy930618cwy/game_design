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