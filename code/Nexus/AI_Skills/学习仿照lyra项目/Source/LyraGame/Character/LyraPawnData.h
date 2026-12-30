// 版权归 Epic Games 所有，保留所有权利。

// 避免重复包含这个头文件。
#pragma once

// 引入主要数据资产的父类 UPrimaryDataAsset。
#include "Engine/DataAsset.h"

// UE 生成的头文件，放在本文件所有 #include 的最后。
#include "LyraPawnData.generated.h"

// 前置声明。第一格可以选择 APawn 或它的子类。
class APawn;

// 前置声明。第二格引用第 27 课定义的输入配置资产。
class ULyraInputConfig;

// 定义角色数据资产的类型。编辑器中的显示名是 Lyra Pawn Data。
UCLASS(BlueprintType, Const, Meta=(DisplayName="Lyra Pawn Data"))
class LYRAGAME_API ULyraPawnData : public UPrimaryDataAsset
{
    // 接入 UE 为这个类生成的代码。
    GENERATED_BODY()

public:
    // 第一格。由数据资产指定要生成的 Pawn 类，例如 Character_Default。
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Lyra|Pawn")
    TSubclassOf<APawn> PawnClass;

    // 第二格。由数据资产指定输入配置，例如 InputData_Hero。
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Lyra|Input")
    TObjectPtr<ULyraInputConfig> InputConfig;
};