// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "ModularGameState.h"
#include "LyraGameState.generated.h"

// 体验管理组件挂在每局共享的游戏状态上。
class ULyraExperienceManagerComponent;

// 由游戏模式指定，服务端和客户端都能访问这一局的游戏状态。
UCLASS()
class LYRAGAME_API ALyraGameState : public AModularGameStateBase
{
    GENERATED_BODY()

public:
    // 引擎提供初始化器，创建这局游戏唯一的体验管理组件。
    ALyraGameState(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

private:
    // 当前游戏状态拥有的默认子对象，游戏模式和玩家状态按类型找到它。
    UPROPERTY()
    TObjectPtr<ULyraExperienceManagerComponent> ExperienceManagerComponent;
};