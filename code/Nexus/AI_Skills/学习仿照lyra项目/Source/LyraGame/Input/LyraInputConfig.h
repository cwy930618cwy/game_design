// 版权归 Epic Games 所有，保留所有权利。

// 避免同一个头文件被重复包含。
#pragma once

// 引入数据资产父类 UDataAsset，下一段要继承它。
#include "Engine/DataAsset.h"

// 引入 FGameplayTag，用来保存输入标签。
#include "GameplayTagContainer.h"

// UE 自动生成的头文件，放在本文件所有 #include 的最后。
#include "LyraInputConfig.generated.h"

// 前置声明。下面只需要保存输入动作的指针。
class UInputAction;

// 输入配置中的一行，把一个输入动作和一个输入标签配成一对。
USTRUCT(BlueprintType)
struct FLyraInputAction
{
    // 接入 UE 为这个结构体生成的代码。
    GENERATED_BODY()

    // 第一列。在数据资产里选择一个输入动作，例如 IA_Move。默认没有选择。
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    TObjectPtr<const UInputAction> InputAction = nullptr;

    // 第二列。在数据资产里选择动作对应的标签，例如 InputTag.Move。
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta=(Categories="InputTag"))
    FGameplayTag InputTag;
};

// 输入配置数据资产。多个角色可以引用同一份配置。
UCLASS(BlueprintType, Const)
class LYRAGAME_API ULyraInputConfig : public UDataAsset
{
    // 接入 UE 为这个类生成的代码。
    GENERATED_BODY()

public:
    // 输入组件绑定动作时调用。入参 InputTag 是要查找的标签，无出参。
    // 返回匹配的输入动作指针，没找到时返回 nullptr。
    UFUNCTION(BlueprintCallable, Category="Lyra|Pawn")
    const UInputAction* FindNativeInputActionForTag(const FGameplayTag& InputTag) const;

    // 保存多行配对。编辑器用每行选中的动作名称作标题，后续由 C++ 绑定响应方法。
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta=(TitleProperty="InputAction"))
    TArray<FLyraInputAction> NativeInputActions;
};