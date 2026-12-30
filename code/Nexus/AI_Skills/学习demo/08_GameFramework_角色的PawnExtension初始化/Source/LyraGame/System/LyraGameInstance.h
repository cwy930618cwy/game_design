// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "CommonGameInstance.h"
#include "LyraGameInstance.generated.h"

// 手写版已有。一个游戏实例为其组件管理器登记阶段的先后关系。
UCLASS(MinimalAPI, Config=Game)
class ULyraGameInstance : public UCommonGameInstance
{
    // 接入 UE 生成的类信息。
    GENERATED_BODY()

public:
    // UE 初始化游戏实例时调用。无入参、无出参、无返回值。
    LYRAGAME_API virtual void Init() override;
};
