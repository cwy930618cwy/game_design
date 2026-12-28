#pragma once

#include "Components/GameStateComponent.h"
#include "LyraExperienceManagerComponent.generated.h"

// 游戏模式传来的本局玩法配置。
class ULyraExperienceDefinition;

// 挂在 GameState 上，负责这一局功能插件的开启和关闭。
UCLASS()
class LYRAGAME_API ULyraExperienceManagerComponent final : public UGameStateComponent
{
	GENERATED_BODY()

public:
	// 游戏模式每局调用一次。输入已选好的玩法配置，按清单激活插件，无返回值。
	void SetCurrentExperience(const ULyraExperienceDefinition* CurrentExperience);

	// UE 传入结束原因。停用本局请求过的插件，无返回值。
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	// 开局时从 UE 查到的插件地址，保存下来，结束时用原地址停用。
	TArray<FString> GameFeaturePluginURLs;
};
