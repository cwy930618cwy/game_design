// 版权归 Epic Games 所有，保留所有权利。
#include "LyraGameState.h"
#include "LyraExperienceManagerComponent.h"

// 每个 GameState 各自创建组件，不在玩家身上重复加载体验。
ALyraGameState::ALyraGameState(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    ExperienceManagerComponent = CreateDefaultSubobject<ULyraExperienceManagerComponent>(TEXT("ExperienceManagerComponent"));
}