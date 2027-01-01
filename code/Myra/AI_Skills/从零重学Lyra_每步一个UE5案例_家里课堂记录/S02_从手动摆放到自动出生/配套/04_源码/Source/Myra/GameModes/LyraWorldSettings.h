#pragma once

#include "GameFramework/WorldSettings.h"
#include "LyraWorldSettings.generated.h"

class ULyraExperienceDefinition;

// 继承原生世界设置，增加「本图默认体验」一项。
// 由 DefaultEngine.ini 的 WorldSettingsClassName 指定为默认类。
UCLASS()
class MYRA_API ALyraWorldSettings : public AWorldSettings
{
    GENERATED_BODY()
public:
    // 把选中的体验类路径解析成主资产 ID，交给 GameMode 加载。
    FPrimaryAssetId GetDefaultGameplayExperience() const;
protected:
    // 在「世界设置 → 游戏模式」选本图默认体验蓝图类。
    UPROPERTY(EditDefaultsOnly, Category = GameMode)
    TSoftClassPtr<ULyraExperienceDefinition> DefaultGameplayExperience;
};
