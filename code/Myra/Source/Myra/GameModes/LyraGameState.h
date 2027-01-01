#pragma once

#include "GameFramework/GameStateBase.h"
#include "LyraGameState.generated.h"

class ULyraExperienceManagerComponent;

// 游戏状态，持有体验组件供 GameMode 加载体验。
UCLASS()
class MYRA_API ALyraGameState : public AGameStateBase
{
    GENERATED_BODY()
public:
    ALyraGameState(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
    // 构造函数创建的体验组件，可见但无需手动添加。
    UPROPERTY(VisibleAnywhere, Category = "Lyra|GameState")
    TObjectPtr<ULyraExperienceManagerComponent> ExperienceManagerComponent;
};
