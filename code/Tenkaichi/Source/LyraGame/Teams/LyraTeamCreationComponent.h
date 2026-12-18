// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入 游戏状态组件头
#include "Components/GameStateComponent.h"

// UHT 生成的反射代码；必须是最后一个 include
#include "LyraTeamCreationComponent.generated.h"

// 前置声明 class ULyraExperienceDefinition
class ULyraExperienceDefinition;
// 前置声明 class ALyraTeamPublicInfo
class ALyraTeamPublicInfo;
// 前置声明 class ALyraTeamPrivateInfo
class ALyraTeamPrivateInfo;
// 前置声明 class ALyraPlayerState
class ALyraPlayerState;
// 前置声明 class AGameModeBase
class AGameModeBase;
// 前置声明 class APlayerController
class APlayerController;
// 前置声明 class ULyraTeamDisplayAsset
class ULyraTeamDisplayAsset;

// 声明为 UCLASS：Blueprintable
UCLASS(Blueprintable)
// 继承游戏状态组件 UGameStateComponent
class ULyraTeamCreationComponent : public UGameStateComponent
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	// ULyraTeamCreationComponent 函数声明
	ULyraTeamCreationComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// ~UObject 接口
// 条件编译：WITH_EDITOR
#if WITH_EDITOR
	// IsDataValid 函数声明
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
// 条件编译结束
#endif
	// ~UObject 接口结束

	// ~UActorComponent 接口
	// BeginPlay 函数声明
	virtual void BeginPlay() override;
	// ~UActorComponent 接口结束

// 访问修饰符 private
private:
	// OnExperienceLoaded 函数声明
	void OnExperienceLoaded(const ULyraExperienceDefinition* Experience);

// 访问修饰符 protected
protected:
	// 要创建的队伍列表（ID → 显示资产；显示资产可以留空）
	UPROPERTY(EditDefaultsOnly, Category = Teams)
	// 定义变量 TeamsToCreate
	TMap<uint8, TObjectPtr<ULyraTeamDisplayAsset>> TeamsToCreate;

	// 属性说明符：EditDefaultsOnly, Category=Teams
	UPROPERTY(EditDefaultsOnly, Category=Teams)
	// 定义变量 PublicTeamInfoClass
	TSubclassOf<ALyraTeamPublicInfo> PublicTeamInfoClass;

	// 属性说明符：EditDefaultsOnly, Category=Teams
	UPROPERTY(EditDefaultsOnly, Category=Teams)
	// 定义变量 PrivateTeamInfoClass
	TSubclassOf<ALyraTeamPrivateInfo> PrivateTeamInfoClass;

// 条件编译：WITH_SERVER_CODE
#if WITH_SERVER_CODE
// 访问修饰符 protected
protected:
	// ServerCreateTeams 函数声明
	virtual void ServerCreateTeams();
	// ServerAssignPlayersToTeams 函数声明
	virtual void ServerAssignPlayersToTeams();

	/** 给指定玩家状态设置队伍 ID。纯观战玩家状态会被剥掉队伍归属 */
	virtual void ServerChooseTeamForPlayer(ALyraPlayerState* PS);

// 访问修饰符 private
private:
	// OnPlayerInitialized 函数声明
	void OnPlayerInitialized(AGameModeBase* GameMode, AController* NewPlayer);
	// ServerCreateTeam 函数声明
	void ServerCreateTeam(int32 TeamId, ULyraTeamDisplayAsset* DisplayAsset);

	/** 返回活跃玩家最少的队伍 ID；没有有效队伍时返回 INDEX_NONE */
	int32 GetLeastPopulatedTeamID() const;
// 条件编译结束
#endif
};
