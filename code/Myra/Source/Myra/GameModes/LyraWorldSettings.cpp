#include "LyraWorldSettings.h"
#include "Engine/AssetManager.h"

// 用资产管理器把软类路径换成主资产 ID；扫描规则缺失时解析会失败并报错。
FPrimaryAssetId ALyraWorldSettings::GetDefaultGameplayExperience() const
{
    FPrimaryAssetId Result;
    if (!DefaultGameplayExperience.IsNull())
    {
        Result = UAssetManager::Get().GetPrimaryAssetIdForPath(DefaultGameplayExperience.ToSoftObjectPath());
        if (!Result.IsValid())
        {
            UE_LOG(LogTemp, Error, TEXT("S02 DefaultGameplayExperience failed to resolve (check Asset Rules)"));
        }
    }
    return Result;
}
