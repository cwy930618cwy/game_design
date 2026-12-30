// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "CommonPlayerController.h"
#include "LyraPlayerController.generated.h"

// 每个控制器关联自己的玩家状态。
class ALyraPlayerState;

// 本地玩家通过这个控制器接管游戏模式生成的角色。
UCLASS(Config=Game)
class LYRAGAME_API ALyraPlayerController : public ACommonPlayerController
{
    GENERATED_BODY()

public:
    // 引擎创建控制器时提供初始化器。
    ALyraPlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    // 无入参，返回当前控制器的玩家状态，尚未关联时允许为空。
    ALyraPlayerState* GetLyraPlayerState() const;
};