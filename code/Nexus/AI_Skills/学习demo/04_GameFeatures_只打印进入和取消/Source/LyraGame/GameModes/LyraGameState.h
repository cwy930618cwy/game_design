#pragma once

#include "GameFramework/GameStateBase.h"
#include "LyraGameState.generated.h"

// 保存本局的玩法管理组件。
class ULyraExperienceManagerComponent;

// 每局只有一个游戏状态，所有角色共用它身上的管理组件。
UCLASS()
class LYRAGAME_API ALyraGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	// UE 创建游戏状态时传入对象初始化器，构造函数无返回值。
	ALyraGameState(const FObjectInitializer& ObjectInitializer);

private:
	// 构造时创建，跟随本局游戏状态一起结束。
	UPROPERTY()
	TObjectPtr<ULyraExperienceManagerComponent> ExperienceManagerComponent;
};
