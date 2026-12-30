// 版权归 Epic Games 所有，保留所有权利。
#include "LyraWorldSettings.h"
#include "Engine/AssetManager.h"
#include "LyraExperienceDefinition.h"

// 只查扫描表，不在选择阶段提前加载整份体验。
FPrimaryAssetId ALyraWorldSettings::GetDefaultGameplayExperience() const
{
    if (DefaultGameplayExperience.IsNull())
    {
        return FPrimaryAssetId();
    }

    return UAssetManager::Get().GetPrimaryAssetIdForPath(DefaultGameplayExperience.ToSoftObjectPath());
}