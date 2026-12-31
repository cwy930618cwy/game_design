#pragma once
#include "Engine/DataAsset.h"
#include "GameFramework/Pawn.h"
#include "Input/LyraInputConfig.h"
#include "LyraPawnData.generated.h"

// 让角色类与它使用的输入配置成对出现。
UCLASS(BlueprintType, Const)
class MYRA_API ULyraPawnData : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    // 后续自动出生时会用这个类，本组手放的实例已决定外形。
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Lyra|Pawn")
    TSubclassOf<APawn> PawnClass;
    // Hero 从这里取第 15 课创建的查找表。
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Lyra|Input")
    TObjectPtr<ULyraInputConfig> InputConfig;
};
