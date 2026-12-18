// 版权声明：Epic Games 保留所有权利

// 引入 队伍创建组件头
#include "LyraTeamCreationComponent.h"
// 引入 Experience 管理器组件头
#include "GameModes/LyraExperienceManagerComponent.h"
// 引入 队伍公开信息头
#include "LyraTeamPublicInfo.h"
// 引入 队伍私有信息头
#include "LyraTeamPrivateInfo.h"
// 引入 玩家状态头（S12 才建）
#include "Player/LyraPlayerState.h"
// 引入 世界头
#include "Engine/World.h"
// 引入 Lyra 游戏模式头
#include "GameModes/LyraGameMode.h"

// 条件编译：WITH_EDITOR
#if WITH_EDITOR
// 引入 数据校验头
#include "Misc/DataValidation.h"
// 条件编译结束
#endif

// 内联 UHT 生成的反射代码
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamCreationComponent)

// ULyraTeamCreationComponent::ULyraTeamCreationComponent 的定义
ULyraTeamCreationComponent::ULyraTeamCreationComponent(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：Super(ObjectInitializer)
	: Super(ObjectInitializer)
{
	// PublicTeamInfoClass = 赋值
	PublicTeamInfoClass = ALyraTeamPublicInfo::StaticClass();
	// PrivateTeamInfoClass = 赋值
	PrivateTeamInfoClass = ALyraTeamPrivateInfo::StaticClass();
}

// 条件编译：WITH_EDITOR
#if WITH_EDITOR
// ULyraTeamCreationComponent::IsDataValid 的定义
EDataValidationResult ULyraTeamCreationComponent::IsDataValid(FDataValidationContext& Context) const
{
	// 定义变量 Result
	EDataValidationResult Result = Super::IsDataValid(Context);

	// @TODO: TEAMS: 校验所有显示资产设置的属性一致！

	// 返回 Result;
	return Result;
}
// 条件编译结束
#endif

// ULyraTeamCreationComponent::BeginPlay 的定义
void ULyraTeamCreationComponent::BeginPlay()
{
	// Super::BeginPlay 的定义
	Super::BeginPlay();

	// 监听 Experience 加载完成
	AGameStateBase* GameState = GetGameStateChecked<AGameStateBase>();
	// 定义变量 ExperienceComponent
	ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
	// 断言
	check(ExperienceComponent);
	// 调用 ExperienceComponent.CallOrRegister_OnExperienceLoaded_HighPriority()
	ExperienceComponent->CallOrRegister_OnExperienceLoaded_HighPriority(FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
}

// ULyraTeamCreationComponent::OnExperienceLoaded 的定义
void ULyraTeamCreationComponent::OnExperienceLoaded(const ULyraExperienceDefinition* Experience)
{
// 条件编译：WITH_SERVER_CODE
#if WITH_SERVER_CODE
	// 判断：HasAuthority(
	if (HasAuthority())
	{
		// ServerCreateTeams 函数声明
		ServerCreateTeams();
		// ServerAssignPlayersToTeams 函数声明
		ServerAssignPlayersToTeams();
	}
// 条件编译结束
#endif
}

// 条件编译：WITH_SERVER_CODE
#if WITH_SERVER_CODE

// ULyraTeamCreationComponent::ServerCreateTeams 的定义
void ULyraTeamCreationComponent::ServerCreateTeams()
{
	// 循环遍历
	for (const auto& KVP : TeamsToCreate)
	{
		// 定义变量 TeamId
		const int32 TeamId = KVP.Key;
		// ServerCreateTeam 函数声明
		ServerCreateTeam(TeamId, KVP.Value);
	}
}

// ULyraTeamCreationComponent::ServerAssignPlayersToTeams 的定义
void ULyraTeamCreationComponent::ServerAssignPlayersToTeams()
{
	// 把已存在的玩家分配到队伍
	AGameStateBase* GameState = GetGameStateChecked<AGameStateBase>();
	// 循环遍历
	for (APlayerState* PS : GameState->PlayerArray)
	{
		// 判断：ALyraPlayerState* LyraPS = Cast<ALyraPlayerS
		if (ALyraPlayerState* LyraPS = Cast<ALyraPlayerState>(PS))
		{
			// ServerChooseTeamForPlayer 函数声明
			ServerChooseTeamForPlayer(LyraPS);
		}
	}

	// 监听新玩家登录
	ALyraGameMode* GameMode = Cast<ALyraGameMode>(GameState->AuthorityGameMode);
	// 断言
	check(GameMode);

	// 调用 OnGameModePlayerInitialized.AddUObject()
	GameMode->OnGameModePlayerInitialized.AddUObject(this, &ThisClass::OnPlayerInitialized);
}

// ULyraTeamCreationComponent::ServerChooseTeamForPlayer 的定义
void ULyraTeamCreationComponent::ServerChooseTeamForPlayer(ALyraPlayerState* PS)
{
	// 判断：PS->IsOnlyASpectator(
	if (PS->IsOnlyASpectator())
	{
		// 调用 PS.SetGenericTeamId()
		PS->SetGenericTeamId(FGenericTeamId::NoTeam);
	}
	// 否则分支
	else
	{
		// 定义变量 TeamID
		const FGenericTeamId TeamID = IntegerToGenericTeamId(GetLeastPopulatedTeamID());
		// 调用 PS.SetGenericTeamId()
		PS->SetGenericTeamId(TeamID);
	}
}

// ULyraTeamCreationComponent::OnPlayerInitialized 的定义
void ULyraTeamCreationComponent::OnPlayerInitialized(AGameModeBase* GameMode, AController* NewPlayer)
{
	// 断言
	check(NewPlayer);
	// 断言
	check(NewPlayer->PlayerState);
	// 判断：ALyraPlayerState* LyraPS = Cast<ALyraPlayerS
	if (ALyraPlayerState* LyraPS = Cast<ALyraPlayerState>(NewPlayer->PlayerState))
	{
		// ServerChooseTeamForPlayer 函数声明
		ServerChooseTeamForPlayer(LyraPS);
	}
}

// ULyraTeamCreationComponent::ServerCreateTeam 的定义
void ULyraTeamCreationComponent::ServerCreateTeam(int32 TeamId, ULyraTeamDisplayAsset* DisplayAsset)
{
	// 断言
	check(HasAuthority());

	// @TODO: 确保队伍还不存在

	// 定义变量 World
	UWorld* World = GetWorld();
	// 断言
	check(World);

	// 定义变量 SpawnInfo
	FActorSpawnParameters SpawnInfo;
	// SpawnInfo.SpawnCollisionHandlingOverride = 赋值
	SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// 定义变量 NewTeamPublicInfo
	ALyraTeamPublicInfo* NewTeamPublicInfo = World->SpawnActor<ALyraTeamPublicInfo>(PublicTeamInfoClass, SpawnInfo);
	// 断言（带格式化消息）
	checkf(NewTeamPublicInfo != nullptr, TEXT("Failed to create public team actor from class %s"), *GetPathNameSafe(*PublicTeamInfoClass));
	// 调用 NewTeamPublicInfo.SetTeamId()
	NewTeamPublicInfo->SetTeamId(TeamId);
	// 调用 NewTeamPublicInfo.SetTeamDisplayAsset()
	NewTeamPublicInfo->SetTeamDisplayAsset(DisplayAsset);

	// 定义变量 NewTeamPrivateInfo
	ALyraTeamPrivateInfo* NewTeamPrivateInfo = World->SpawnActor<ALyraTeamPrivateInfo>(PrivateTeamInfoClass, SpawnInfo);
	// 断言（带格式化消息）
	checkf(NewTeamPrivateInfo != nullptr, TEXT("Failed to create private team actor from class %s"), *GetPathNameSafe(*PrivateTeamInfoClass));
	// 调用 NewTeamPrivateInfo.SetTeamId()
	NewTeamPrivateInfo->SetTeamId(TeamId);
}

// ULyraTeamCreationComponent::GetLeastPopulatedTeamID 的定义
int32 ULyraTeamCreationComponent::GetLeastPopulatedTeamID() const
{
	// 定义变量 NumTeams
	const int32 NumTeams = TeamsToCreate.Num();
	// 判断：NumTeams > 0
	if (NumTeams > 0)
	{
		// 定义变量 TeamMemberCounts
		TMap<int32, uint32> TeamMemberCounts;
		// 调用 TeamMemberCounts.Reserve()
		TeamMemberCounts.Reserve(NumTeams);

		// 循环遍历
		for (const auto& KVP : TeamsToCreate)
		{
			// 定义变量 TeamId
			const int32 TeamId = KVP.Key;
			// 调用 TeamMemberCounts.Add()
			TeamMemberCounts.Add(TeamId, 0);
		}

		// 定义变量 GameState
		AGameStateBase* GameState = GetGameStateChecked<AGameStateBase>();
		// 循环遍历
		for (APlayerState* PS : GameState->PlayerArray)
		{
			// 判断：ALyraPlayerState* LyraPS = Cast<ALyraPlayerS
			if (ALyraPlayerState* LyraPS = Cast<ALyraPlayerState>(PS))
			{
				// 定义变量 PlayerTeamID
				const int32 PlayerTeamID = LyraPS->GetTeamId();

				// 判断：(PlayerTeamID != INDEX_NONE) && !LyraPS->IsI
				if ((PlayerTeamID != INDEX_NONE) && !LyraPS->IsInactive())	// do not count unassigned or disconnected players
				{
					// 断言
					check(TeamMemberCounts.Contains(PlayerTeamID))
					// TeamMemberCounts[PlayerTeamID] += 赋值
					TeamMemberCounts[PlayerTeamID] += 1;
				}
			}
		}

		// 按人数最少排序，人数相同再按队伍 ID 排
		int32 BestTeamId = INDEX_NONE;
		// 定义变量 BestPlayerCount
		uint32 BestPlayerCount = TNumericLimits<uint32>::Max();
		// 循环遍历
		for (const auto& KVP : TeamMemberCounts)
		{
			// 定义变量 TestTeamId
			const int32 TestTeamId = KVP.Key;
			// 定义变量 TestTeamPlayerCount
			const uint32 TestTeamPlayerCount = KVP.Value;

			// 判断：TestTeamPlayerCount < BestPlayerCount
			if (TestTeamPlayerCount < BestPlayerCount)
			{
				// BestTeamId = 赋值
				BestTeamId = TestTeamId;
				// BestPlayerCount = 赋值
				BestPlayerCount = TestTeamPlayerCount;
			}
			// 否则分支
			else if (TestTeamPlayerCount == BestPlayerCount)
			{
				// 判断：(TestTeamId < BestTeamId) || (BestTeamId == 
				if ((TestTeamId < BestTeamId) || (BestTeamId == INDEX_NONE))
				{
					// BestTeamId = 赋值
					BestTeamId = TestTeamId;
					// BestPlayerCount = 赋值
					BestPlayerCount = TestTeamPlayerCount;
				}
			}
		}

		// 返回 BestTeamId;
		return BestTeamId;
	}

	// 返回 INDEX_NONE;
	return INDEX_NONE;
}
// 条件编译结束
#endif	// WITH_SERVER_CODE
