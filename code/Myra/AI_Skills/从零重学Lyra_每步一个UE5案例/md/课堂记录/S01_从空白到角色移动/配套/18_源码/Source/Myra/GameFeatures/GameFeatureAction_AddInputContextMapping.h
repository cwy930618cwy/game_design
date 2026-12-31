#pragma once
#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "GameFeatureAction_AddInputContextMapping.generated.h"

// S01 只使用映射与优先级结构，不启动完整的 Game Feature。
USTRUCT(BlueprintType)
struct MYRA_API FInputMappingContextAndPriority
{
    GENERATED_BODY()
    // 子蓝图选择自己的 IMC。
    UPROPERTY(EditAnywhere, Category="Input")
    TSoftObjectPtr<UInputMappingContext> InputMapping;
    // 数字越高，映射优先级越高。
    UPROPERTY(EditAnywhere, Category="Input")
    int32 Priority = 0;
};
