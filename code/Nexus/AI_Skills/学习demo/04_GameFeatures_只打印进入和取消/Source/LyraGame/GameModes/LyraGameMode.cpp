#include "LyraGameMode.h"
#include "LyraGameState.h"
#include "LyraExperienceDefinition.h"
#include "LyraExperienceManagerComponent.h"

// UE 传入对象初始化器。让引擎本局创建带有玩法管理组件的游戏状态。
ALyraGameMode::ALyraGameMode(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	GameStateClass = ALyraGameState::StaticClass();
}

// 开局入口。教学版只用一份 C++ 默认玩法，无参数和返回值。
void ALyraGameMode::InitGameState()
{
	Super::InitGameState();

	// 从刚刚创建的游戏状态上找到管理组件。
	ULyraExperienceManagerComponent* ExperienceComponent =
		GameState->FindComponentByClass<ULyraExperienceManagerComponent>();

	// 从玩法类读取默认配置，把这局要开启的插件交给管理组件。
	ExperienceComponent->SetCurrentExperience(GetDefault<ULyraExperienceDefinition>());
}
