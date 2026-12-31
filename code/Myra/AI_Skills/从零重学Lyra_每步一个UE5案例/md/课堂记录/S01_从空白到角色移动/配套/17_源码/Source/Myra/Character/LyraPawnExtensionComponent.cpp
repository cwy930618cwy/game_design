#include "LyraPawnExtensionComponent.h"
#include "LyraGameplayTags.h"
#include "Engine/World.h"

// 组件登记到当前角色，只有游戏世界才需要跟踪状态。
void ULyraPawnExtensionComponent::OnRegister()
{
    Super::OnRegister();
    if (GetWorld() && GetWorld()->IsGameWorld()) RegisterInitStateFeature();
}

// 开始时先尝试一轮。条件不足时由后续回调重试。
void ULyraPawnExtensionComponent::BeginPlay()
{
    Super::BeginPlay();
    CheckDefaultInitialization();
}

// 销毁前撤销登记。
void ULyraPawnExtensionComponent::EndPlay(const EEndPlayReason::Type Reason)
{
    UnregisterInitStateFeature();
    Super::EndPlay(Reason);
}

// 只前进到满足条件的最后一站。
void ULyraPawnExtensionComponent::CheckDefaultInitialization()
{
    using namespace LyraGameplayTags;
    static const TArray<FGameplayTag> Chain = {
        InitState_Spawned, InitState_DataAvailable, InitState_DataInitialized, InitState_GameplayReady
    };
    // 先从空状态进入第一站，后面的函数只能从表里已有的一站继续。
    if (!GetInitState().IsValid())
    {
        TryToChangeInitState(InitState_Spawned);
    }
    ContinueInitStateChain(Chain);
}

// 单机练习中只接受第一次有效的角色数据。
void ULyraPawnExtensionComponent::SetPawnData(const ULyraPawnData* InPawnData)
{
    if (!InPawnData || PawnData) return;
    PawnData = InPawnData;
    UE_LOG(LogTemp, Display, TEXT("S01 PawnData=%s"), *GetNameSafe(InPawnData));
    CheckDefaultInitialization();
}

// 教学版只检查本组件需要的资料，输入条件由 Hero 负责。
bool ULyraPawnExtensionComponent::CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag Current, FGameplayTag Desired) const
{
    using namespace LyraGameplayTags;
    if (!Current.IsValid() && Desired == InitState_Spawned) return GetOwner() != nullptr;
    if (Current == InitState_Spawned && Desired == InitState_DataAvailable) return PawnData != nullptr;
    if (Current == InitState_DataAvailable && Desired == InitState_DataInitialized) return PawnData && PawnData->InputConfig != nullptr;
    return Current == InitState_DataInitialized && Desired == InitState_GameplayReady;
}
