#pragma once

#include "GameFramework/PlayerController.h"
#include "LyraPlayerController.generated.h"

// 本工程的玩家控制器占位类，供 GameMode 默认值选用。
UCLASS()
class MYRA_API ALyraPlayerController : public APlayerController
{
    GENERATED_BODY()
public:
    ALyraPlayerController();
};
