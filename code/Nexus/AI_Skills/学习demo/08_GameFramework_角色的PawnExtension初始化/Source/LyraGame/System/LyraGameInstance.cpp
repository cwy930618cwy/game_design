// 版权归 Epic Games 所有，保留所有权利。
#include "LyraGameInstance.h"
#include "Components/GameFrameworkComponentManager.h"
#include "LyraGameplayTags.h"

// 手写版已有。UE 启动游戏实例时调用，无参数、无返回值。
void ULyraGameInstance::Init()
{
    // 让父类先初始化游戏实例及其子系统。
    Super::Init();

    // this 是游戏实例。返回该实例已有的组件管理器指针。
    UGameFrameworkComponentManager* ComponentManager =
        GetSubsystem<UGameFrameworkComponentManager>(this);

    // 下面只登记先后关系。角色自己的进度在组件里推进。
    if (ensure(ComponentManager))
    {
        // 参数依次为新阶段、是否插到参照阶段之前、参照阶段。空标签加 false 表示追加。
        ComponentManager->RegisterInitState(
            LyraGameplayTags::InitState_Spawned, false, FGameplayTag());

        // DataAvailable 排在 Spawned 之后。
        ComponentManager->RegisterInitState(
            LyraGameplayTags::InitState_DataAvailable, false, LyraGameplayTags::InitState_Spawned);

        // DataInitialized 排在 DataAvailable 之后。
        ComponentManager->RegisterInitState(
            LyraGameplayTags::InitState_DataInitialized, false, LyraGameplayTags::InitState_DataAvailable);

        // GameplayReady 排在 DataInitialized 之后。
        ComponentManager->RegisterInitState(
            LyraGameplayTags::InitState_GameplayReady, false, LyraGameplayTags::InitState_DataInitialized);
    }
}
