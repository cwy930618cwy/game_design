#include "LyraGameState.h"
#include "LyraExperienceManagerComponent.h"

// 随游戏状态创建体验组件，蓝图组件树里能直接看到它。
ALyraGameState::ALyraGameState(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    ExperienceManagerComponent = CreateDefaultSubobject<ULyraExperienceManagerComponent>(TEXT("ExperienceManagerComponent"));
}
