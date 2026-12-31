# Source/Myra/GameFeatures/GameFeatureAction_AddInputContextMapping.h

<!-- S01-STEP-CODE -->

[第 18 课](#s18)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s18"></a>

## 第 18 课 · 让Hero接通W键

[回到本课](../../../课堂记录/S01_从空白到角色移动/18_让Hero接通W键.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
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
~~~
