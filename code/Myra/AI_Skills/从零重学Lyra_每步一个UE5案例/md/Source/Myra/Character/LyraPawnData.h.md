# Source/Myra/Character/LyraPawnData.h

<!-- S01-STEP-CODE -->

[第 16 课](#s16)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s16"></a>

## 第 16 课 · 用PawnData组合角色和输入

[回到本课](../../../课堂记录/S01_从空白到角色移动/16_用PawnData组合角色和输入.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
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
~~~
