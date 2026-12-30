// 版权归 Epic Games 所有，保留所有权利。
#include "LyraPlayerController.h"
#include "LyraPlayerState.h"

// 由父类保留接管、创建输入组件和控制权变化的标准流程。
ALyraPlayerController::ALyraPlayerController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

// 返回游戏模式指定的玩家状态类型。
ALyraPlayerState* ALyraPlayerController::GetLyraPlayerState() const
{
	return CastChecked<ALyraPlayerState>(PlayerState, ECastCheckedType::NullAllowed);
}
