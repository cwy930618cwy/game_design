// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Engine/DataAsset.h"
#include "LyraExperienceDefinition.generated.h"

// 复用 S01 中已经定义的角色数据。
class ULyraPawnData;

// 一局游戏的体验定义。每个子蓝图可以选择自己的默认角色配置。
UCLASS(BlueprintType, Const)
class LYRAGAME_API ULyraExperienceDefinition : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    // 由体验蓝图的类默认值提供，游戏模式据此选择 PawnClass。
    UPROPERTY(EditDefaultsOnly, Category=Gameplay)
    TObjectPtr<const ULyraPawnData> DefaultPawnData;
};
```