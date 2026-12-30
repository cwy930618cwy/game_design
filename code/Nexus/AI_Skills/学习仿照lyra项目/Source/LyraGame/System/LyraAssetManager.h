// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Engine/AssetManager.h"
#include "LyraAssetManager.generated.h"

// 角色配置的具体字段只在实现文件中使用。
class ULyraPawnData;

// 引擎按 DefaultEngine.ini 创建这个全局资产管理器。
UCLASS(Config=Game)
class LYRAGAME_API ULyraAssetManager : public UAssetManager
{
    GENERATED_BODY()

public:
    // 游戏模式和体验组件调用。无入参，返回引擎持有的管理器引用。
    static ULyraAssetManager& Get();

    // 当体验没有指定角色时调用。无入参，返回项目的后备配置或空指针。
    const ULyraPawnData* GetDefaultPawnData() const;

private:
    // 从 DefaultGame.ini 读取后备角色数据的软引用。
    UPROPERTY(Config)
    TSoftObjectPtr<ULyraPawnData> DefaultPawnData;
};