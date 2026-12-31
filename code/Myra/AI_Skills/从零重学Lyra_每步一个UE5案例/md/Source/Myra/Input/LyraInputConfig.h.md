# Source/Myra/Input/LyraInputConfig.h

<!-- S01-STEP-CODE -->

[第 15 课](#s15)

下面按课号给出文件的完整内容。已有文件请对照当前课号合并，不要把两个版本首尾相接。

<a id="s15"></a>

## 第 15 课 · 用标签找到输入动作

[回到本课](../../../课堂记录/S01_从空白到角色移动/15_用标签找到输入动作.md) · [总入口](../../../课堂记录/S01_从空白到角色移动/00_明天从这里开始.md)

~~~cpp
#pragma once
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "InputAction.h"
#include "LyraInputConfig.generated.h"

// 一行表示一个动作及其用途。
USTRUCT(BlueprintType)
struct MYRA_API FLyraInputAction
{
    GENERATED_BODY()
    // 数据资产里选择实际动作。
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TObjectPtr<const UInputAction> InputAction = nullptr;
    // C++ 使用这个标签查找动作。
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(Categories="InputTag"))
    FGameplayTag InputTag;
};

// 把移动、视角等原生动作集中在一份资产中。
UCLASS(BlueprintType, Const)
class MYRA_API ULyraInputConfig : public UDataAsset
{
    GENERATED_BODY()
public:
    // 由 Hero 通过输入组件查询，没找到返回空指针。
    const UInputAction* FindNativeInputActionForTag(const FGameplayTag& Tag, bool bLogNotFound = true) const;
    // 由 InputData_Hero 填写，每个标签只放一行。
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
    TArray<FLyraInputAction> NativeInputActions;
};
~~~
