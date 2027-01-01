#pragma once

#include "Engine/DataAsset.h"
#include "LyraExperienceDefinition.generated.h"

class ULyraPawnData;

// 一份体验登记本局默认用哪份角色数据；做成蓝图类供世界设置点名。
UCLASS(BlueprintType, Const)
class MYRA_API ULyraExperienceDefinition : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    ULyraExperienceDefinition();

    // 本局默认给玩家用的角色数据，由体验蓝图在「类默认值」里选。
    UPROPERTY(EditDefaultsOnly, Category = Gameplay)
    TObjectPtr<const ULyraPawnData> DefaultPawnData;
};
