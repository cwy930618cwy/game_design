// 版权归 Epic Games 所有，保留所有权利。
#include "LyraAssetManager.h"
#include "Character/LyraPawnData.h"

// 复用 UE 创建的唯一资产管理器，配置中的管理器类型必须与这里一致。
ULyraAssetManager& ULyraAssetManager::Get()
{
    return *CastChecked<ULyraAssetManager>(&UAssetManager::Get());
}

// 仅在需要后备配置时取出软引用指向的资产。
const ULyraPawnData* ULyraAssetManager::GetDefaultPawnData() const
{
    return DefaultPawnData.LoadSynchronous();
}