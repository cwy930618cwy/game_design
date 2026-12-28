#pragma once

#include "GameFramework/GameModeBase.h"
#include "LyraGameMode.generated.h"

// 在关卡的 GameMode Override 中选这个类，即可使用 Demo 04。
UCLASS()
class LYRAGAME_API ALyraGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	// UE 传入对象初始化器，构造函数指定本局使用的 GameState 类。
	ALyraGameMode(const FObjectInitializer& ObjectInitializer);

	// 游戏状态创建后由 UE 调用一次，交给管理组件开启玩法，无参数和返回值。
	virtual void InitGameState() override;
};
