#include "LyraExperienceManagerComponent.h"
#include "LyraExperienceDefinition.h"
#include "System/LyraAssetManager.h"
#include "Engine/AssetManager.h"

// 主资产 ID 对应体验蓝图类，同步加载后取类默认对象作为当前体验。
void ULyraExperienceManagerComponent::SetCurrentExperience(FPrimaryAssetId ExperienceId)
{
    FSoftObjectPath AssetPath = ULyraAssetManager::Get().GetPrimaryAssetPath(ExperienceId);
    TSubclassOf<ULyraExperienceDefinition> AssetClass = Cast<UClass>(AssetPath.TryLoad());
    if (!AssetClass)
    {
        UE_LOG(LogTemp, Error, TEXT("S02 experience class not found for %s"), *ExperienceId.ToString());
        return;
    }
    CurrentExperience = GetDefault<ULyraExperienceDefinition>(AssetClass);
    OnExperienceLoaded.Broadcast(CurrentExperience);
}

// 已加载就立即回调，否则把委托留到加载完成时执行。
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

// 供调用方读取已加载的体验，未就绪时断言。
const ULyraExperienceDefinition* ULyraExperienceManagerComponent::GetCurrentExperienceChecked() const
{
    check(IsExperienceLoaded());
    return CurrentExperience;
}

// 只要当前体验对象存在就视为已加载。
bool ULyraExperienceManagerComponent::IsExperienceLoaded() const
{
    return CurrentExperience != nullptr;
}
