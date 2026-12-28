#include "LyraGameState.h"
#include "LyraExperienceManagerComponent.h"

// UE 传入初始化器。游戏状态创建时自动装好管理组件，无需手动挂载。
ALyraGameState::ALyraGameState(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ExperienceManagerComponent = CreateDefaultSubobject<ULyraExperienceManagerComponent>(TEXT("ExperienceManagerComponent"));
}
