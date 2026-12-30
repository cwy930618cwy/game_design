// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "ModularPlayerController.h"
#include "CommonPlayerController.generated.h"

// 保留 Lyra 控制器的通用父类，S02 先使用模块化控制器的接管流程。
UCLASS(MinimalAPI, Config=Game)
class ACommonPlayerController : public AModularPlayerController
{
	GENERATED_BODY()

public:
	// 由引擎传入初始化器，交给父类。
	COMMONGAME_API ACommonPlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
