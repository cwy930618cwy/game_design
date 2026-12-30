// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Engine/DataAsset.h"
#include "LyraPawnData.generated.h"

// 角色数据可以引用的 Pawn 基类。
class APawn;

// 手写版角色数据的最小摘录。初始化规则只看有没有选中这份资产。
UCLASS(BlueprintType, Const, Meta=(DisplayName="Lyra Pawn Data"))
class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset
{
    // 接入 UE 生成的类信息。
    GENERATED_BODY()

public:
    // 由资产指定要生成的 Pawn 类。本例不负责生成 Pawn，也不读取这个字段。
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Lyra|Pawn")
    TSubclassOf<APawn> PawnClass;
};
