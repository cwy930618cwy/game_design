#include "LyraGameInstance.h"
#include "Components/GameFrameworkComponentManager.h"
#include "LyraGameplayTags.h"

// 第二个参数为 false，把新阶段放在第三个参数指定的阶段之后。
void ULyraGameInstance::Init()
{
    Super::Init();
    using namespace LyraGameplayTags;
    if (auto* Manager = GetSubsystem<UGameFrameworkComponentManager>())
    {
        Manager->RegisterInitState(InitState_Spawned, false, FGameplayTag());
        Manager->RegisterInitState(InitState_DataAvailable, false, InitState_Spawned);
        Manager->RegisterInitState(InitState_DataInitialized, false, InitState_DataAvailable);
        Manager->RegisterInitState(InitState_GameplayReady, false, InitState_DataInitialized);
    }
}
