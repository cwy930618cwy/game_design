#include "LyraExperienceManagerComponent.h"
#include "LyraExperienceDefinition.h"
#include "System/LyraAssetManager.h"
#include "Engine/AssetManager.h"
#include "Net/UnrealNetwork.h"

// 对照 Lyra Source/LyraGame/GameModes/LyraExperienceManagerComponent.cpp:36-40。
ULyraExperienceManagerComponent::ULyraExperienceManagerComponent(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
}

// 对照 Lyra 同文件:56-68。
void ULyraExperienceManagerComponent::SetCurrentExperience(FPrimaryAssetId ExperienceId)
{
    ULyraAssetManager& AssetManager = ULyraAssetManager::Get();
    FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(ExperienceId);
    TSubclassOf<ULyraExperienceDefinition> AssetClass = Cast<UClass>(AssetPath.TryLoad());
    check(AssetClass);
    const ULyraExperienceDefinition* Experience = GetDefault<ULyraExperienceDefinition>(AssetClass);

    check(Experience != nullptr);
    check(CurrentExperience == nullptr);
    CurrentExperience = Experience;
    StartExperienceLoad();
}

// 对照 Lyra 同文件:82-92。
void ULyraExperienceManagerComponent::CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate&& Delegate)
{
    if (IsExperienceLoaded())
    {
        Delegate.Execute(CurrentExperience);
    }
    else
    {
        OnExperienceLoaded.Add(MoveTemp(Delegate));
    }
}

// 对照 Lyra 同文件:95-99。
const ULyraExperienceDefinition* ULyraExperienceManagerComponent::GetCurrentExperienceChecked() const
{
    check(LoadState == ELyraExperienceLoadState::Loaded);
    check(CurrentExperience != nullptr);
    return CurrentExperience;
}

// 对照 Lyra 同文件:101-103。
bool ULyraExperienceManagerComponent::IsExperienceLoaded() const
{
    return (LoadState == ELyraExperienceLoadState::Loaded) && (CurrentExperience != nullptr);
}

// 对照 Lyra 同文件:118-120。
void ULyraExperienceManagerComponent::OnRep_CurrentExperience()
{
    StartExperienceLoad();
}

// 对照 Lyra 同文件:123-212。
// Myra 没有 Bundle / ActionSets / GameFeatures 要异步加载，直接转入 OnExperienceLoadComplete。
void ULyraExperienceManagerComponent::StartExperienceLoad()
{
    check(CurrentExperience != nullptr);
    check(LoadState == ELyraExperienceLoadState::Unloaded);
    LoadState = ELyraExperienceLoadState::Loading;
    OnExperienceLoadComplete();
}

// 对照 Lyra 同文件:214-288。
// Myra 没有 GameFeaturePluginURLs 要收集，直接转入 OnExperienceFullLoadCompleted。
void ULyraExperienceManagerComponent::OnExperienceLoadComplete()
{
    check(LoadState == ELyraExperienceLoadState::Loading);
    check(CurrentExperience != nullptr);
    OnExperienceFullLoadCompleted();
}

// 对照 Lyra 同文件:289-355 的 LoadState = Loaded 与广播部分。
// Myra 没有随机延迟与 Actions 激活，保留状态切换与广播顺序。
void ULyraExperienceManagerComponent::OnExperienceFullLoadCompleted()
{
    check(LoadState != ELyraExperienceLoadState::Loaded);
    LoadState = ELyraExperienceLoadState::Loaded;
    OnExperienceLoaded.Broadcast(CurrentExperience);
    OnExperienceLoaded.Clear();
}

// 对照 Lyra 同文件:370-376。
void ULyraExperienceManagerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ThisClass, CurrentExperience);
}
