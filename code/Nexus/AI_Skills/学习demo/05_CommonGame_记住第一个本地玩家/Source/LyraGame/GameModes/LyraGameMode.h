#pragma once

#include "GameFramework/GameModeBase.h"
#include "LyraGameMode.generated.h"

// 在练习关卡中选择这个游戏模式，让 UE 使用带有 J 键操作的控制器。
UCLASS()
class LYRAGAME_API ALyraGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	// UE 创建游戏模式时传入对象初始化器。构造函数设置玩家控制器类型，无返回值。
	ALyraGameMode(const FObjectInitializer& ObjectInitializer);
};
