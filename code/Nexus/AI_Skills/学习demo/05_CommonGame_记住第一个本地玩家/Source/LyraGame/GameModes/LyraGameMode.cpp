#include "LyraGameMode.h"
#include "Player/LyraPlayerController.h"

// UE 传入初始化器，交给父类。这里只保留 Lyra 设置玩家控制器的那一步。
ALyraGameMode::ALyraGameMode(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// 指定控制器类型。UE 生成控制器时会自动创建 ALyraPlayerController。
	PlayerControllerClass = ALyraPlayerController::StaticClass();
}
