#pragma once

#include "Engine/AssetManager.h"
#include "LyraAssetManager.generated.h"

class ULyraPawnData;

// 工程自定义的资产管理器，提供体验未指定时的后备角色数据。
// 由 DefaultEngine.ini 的 AssetManagerClassName 指定为默认类。
UCLASS(Config = Game)
class MYRA_API ULyraAssetManager : public UAssetManager
{
    GENERATED_BODY()
public:
    // 返回本工程唯一的资产管理器单例。
    static ULyraAssetManager& Get();

    // 返回配置里指定的后备 PawnData，同步加载。
    const ULyraPawnData* GetDefaultPawnData() const;
protected:
    // 体验没填 DefaultPawnData 时用的后备值，从 DefaultGame.ini 读取。
    UPROPERTY(Config)
    TSoftObjectPtr<ULyraPawnData> DefaultPawnData;
};
