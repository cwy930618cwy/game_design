// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "GameFramework/WorldSettings.h"
#include "LyraWorldSettings.generated.h"

// 关卡只保存体验蓝图的类路径。
class ULyraExperienceDefinition;

// 让使用这个世界设置类的关卡单独指定本局体验。
UCLASS()
class LYRAGAME_API ALyraWorldSettings : public AWorldSettings
{
    GENERATED_BODY()

public:
    // 游戏模式选体验时调用。无入参，未指定或未扫描时返回无效标识。
    FPrimaryAssetId GetDefaultGameplayExperience() const;

protected:
    // 世界设置面板里选择的体验蓝图类，允许留空。
    UPROPERTY(EditDefaultsOnly, Category=GameMode)
    TSoftClassPtr<ULyraExperienceDefinition> DefaultGameplayExperience;
};
```