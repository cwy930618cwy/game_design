// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 引入自己的头文件
#include "LyraBotCreationComponent.h"
// 引入游戏模式头（S08 第 9 轮已建）
#include "LyraGameMode.h"
// 引入世界头；UWorld 需要
#include "Engine/World.h"
// 引入玩家状态头；APlayerState 需要
#include "GameFramework/PlayerState.h"
// 引入 Experience 管理器组件头（S08 第 5 轮已建）
#include "GameModes/LyraExperienceManagerComponent.h"
// 引入开发者设置头；ULyraDeveloperSettings 在这里
#include "Development/LyraDeveloperSettings.h"
// 引入 Pawn 扩展组件头；ULyraPawnExtensionComponent 在这里
#include "Character/LyraPawnExtensionComponent.h"
// 引入 AI 控制器头；AAIController 在这里
#include "AIController.h"
// 引入游戏静态工具头；UGameplayStatics 需要
#include "Kismet/GameplayStatics.h"
// 引入 Lyra 血量组件头；ULyraHealthComponent 在这里
#include "Character/LyraHealthComponent.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraBotCreationComponent)

// 构造函数：转发 ObjectInitializer 给父类
ULyraBotCreationComponent::ULyraBotCreationComponent(const FObjectInitializer& ObjectInitializer)
// 初始化列表：转发给父类 UGameStateComponent
	: Super(ObjectInitializer)
{
}

// 覆写 BeginPlay：注册 Experience 加载完成的低优先级回调
void ULyraBotCreationComponent::BeginPlay()
{
// 先调父类
	Super::BeginPlay();

// 监听 Experience 加载完成
	// Listen for the experience load to complete
// 取游戏状态（GetGameStateChecked 取不到会断言）
	AGameStateBase* GameState = GetGameStateChecked<AGameStateBase>();
// 在游戏状态上找 Experience 管理器组件
	ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
// 组件必须存在
	check(ExperienceComponent);
// 注册低优先级回调（加载完调 OnExperienceLoaded）
	ExperienceComponent->CallOrRegister_OnExperienceLoaded_LowPriority(FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
}

// Experience 加载完成回调：服务器权威端才创建机器人
void ULyraBotCreationComponent::OnExperienceLoaded(const ULyraExperienceDefinition* Experience)
{
// 服务器代码专属条件编译
#if WITH_SERVER_CODE
// 只有服务器权威端才做
	if (HasAuthority())
	{
// 开始创建机器人
		ServerCreateBots();
	}
// 服务器代码条件编译结束
#endif
}

// 服务器代码专属条件编译开始
#if WITH_SERVER_CODE

// 覆写蓝图事件 ServerCreateBots（必须带 _Implementation 后缀）
void ULyraBotCreationComponent::ServerCreateBots_Implementation()
{
// 没配机器人控制器类就不生成
	if (BotControllerClass == nullptr)
	{
// 直接返回
		return;
	}

// 把「剩余名字」重置成配置里的名字列表
	RemainingBotNames = RandomBotNames;

// 决定要生成多少个机器人
	// Determine how many bots to spawn
// 先取默认数量
	int32 EffectiveBotCount = NumBotsToCreate;

// 让开发者设置有机会覆盖它
	// Give the developer settings a chance to override it
// 编辑器里才读开发者设置
	if (GIsEditor)
	{
// 取开发者设置 CDO
		const ULyraDeveloperSettings* DeveloperSettings = GetDefault<ULyraDeveloperSettings>();
		
// 开发者设置里打开了覆盖
		if (DeveloperSettings->bOverrideBotCount)
		{
// 用开发者设置里的数量
			EffectiveBotCount = DeveloperSettings->OverrideNumPlayerBotsToSpawn;
		}
	}

// 让 URL 选项也有机会覆盖它
	// Give the URL a chance to override it
// 能取到游戏模式基类
	if (AGameModeBase* GameModeBase = GetGameMode<AGameModeBase>())
	{
// 从 OptionsString 读 NumBots 整数选项
		EffectiveBotCount = UGameplayStatics::GetIntOption(GameModeBase->OptionsString, TEXT("NumBots"), EffectiveBotCount);
	}

// 循环生成
	// Create them
// 循环 EffectiveBotCount 次
	for (int32 Count = 0; Count < EffectiveBotCount; ++Count)
	{
// 每次生成一个机器人
		SpawnOneBot();
	}
}

// 生成机器人名字：先从名单里随机挑，名单空了就随机编号拼
FString ULyraBotCreationComponent::CreateBotName(int32 PlayerIndex)
{
// 结果名字
	FString Result;
// 名单里还有名字
	if (RemainingBotNames.Num() > 0)
	{
// 随机挑一个下标
		const int32 NameIndex = FMath::RandRange(0, RemainingBotNames.Num() - 1);
// 取这个名字
		Result = RemainingBotNames[NameIndex];
// 从名单里移除（RemoveAtSwap：把末尾元素挪过来）
		RemainingBotNames.RemoveAtSwap(NameIndex);
	}
// 名单空了
	else
	{
//@TODO: 目前只有玩家才会初始化 PlayerId
		//@TODO: PlayerId is only being initialized for players right now
// 随机取一个 260~360 的编号
		PlayerIndex = FMath::RandRange(260, 260+100);
// 拼成 "Tinplate <数字>"
		Result = FString::Printf(TEXT("Tinplate %d"), PlayerIndex);
	}
// 返回名字
	return Result;
}

// 生成一个机器人
void ULyraBotCreationComponent::SpawnOneBot()
{
// 生成参数
	FActorSpawnParameters SpawnInfo;
// 碰撞处理：总是生成（不管撞到什么）
	SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
// 覆盖关卡：用组件所在的关卡
	SpawnInfo.OverrideLevel = GetComponentLevel();
// 临时标记：不存进地图
	SpawnInfo.ObjectFlags |= RF_Transient;
// 生成 AI 控制器（位置与朝向都是零）
	AAIController* NewController = GetWorld()->SpawnActor<AAIController>(BotControllerClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnInfo);

// 生成成功
	if (NewController != nullptr)
	{
// 取 Lyra 游戏模式
		ALyraGameMode* GameMode = GetGameMode<ALyraGameMode>();
// 必须存在
		check(GameMode);

// 玩家状态存在
		if (NewController->PlayerState != nullptr)
		{
// 用 CreateBotName 给机器人起名（按 PlayerId）
			NewController->PlayerState->SetPlayerName(CreateBotName(NewController->PlayerState->GetPlayerId()));
		}

// 调游戏模式的通用玩家初始化
		GameMode->GenericPlayerInitialization(NewController);
// 让游戏模式重启（生成 Pawn）
		GameMode->RestartPlayer(NewController);

// 已经生成了 Pawn
		if (NewController->GetPawn() != nullptr)
		{
// 在 Pawn 上找扩展组件
			if (ULyraPawnExtensionComponent* PawnExtComponent = NewController->GetPawn()->FindComponentByClass<ULyraPawnExtensionComponent>())
			{
// 检查默认初始化
				PawnExtComponent->CheckDefaultInitialization();
			}
		}

// 把新控制器加进已生成列表
		SpawnedBotList.Add(NewController);
	}
}

// 删除一个机器人（随机挑一个）
void ULyraBotCreationComponent::RemoveOneBot()
{
// 列表非空才删
	if (SpawnedBotList.Num() > 0)
	{
// 目前随机删一个（反正机器人都一样）；以后可以按技巧高低等挑
		// Right now this removes a random bot as they're all the same; could prefer to remove one
		// that's high skill or low skill or etc... depending on why you are removing one
// 随机取一个下标
		const int32 BotToRemoveIndex = FMath::RandRange(0, SpawnedBotList.Num() - 1);

// 取要删的控制器
		AAIController* BotToRemove = SpawnedBotList[BotToRemoveIndex];
// 从列表里移除
		SpawnedBotList.RemoveAtSwap(BotToRemoveIndex);

// 控制器有效
		if (BotToRemove)
		{
// 能找出血量组件就自杀，否则直接销毁 Actor
			// If we can find a health component, self-destruct it, otherwise just destroy the actor
// 取它控制的 Pawn
			if (APawn* ControlledPawn = BotToRemove->GetPawn())
			{
// 找血量组件
				if (ULyraHealthComponent* HealthComponent = ULyraHealthComponent::FindHealthComponent(ControlledPawn))
				{
// 注意：目前效果并不完全理想 —— 控制器销毁时玩家状态也立刻没了，
					// Note, right now this doesn't work quite as desired: as soon as the player state goes away when
// 死亡动画之类的能力会被立刻打断
					// the controller is destroyed, the abilities like the death animation will be interrupted immediately
// 让血量组件自杀
					HealthComponent->DamageSelfDestruct();
				}
// 没有血量组件
				else
				{
// 直接销毁 Pawn
					ControlledPawn->Destroy();
				}
			}

// 销毁控制器（会让它 Logout 等）
			// Destroy the controller (will cause it to Logout, etc...)
// 销毁控制器
			BotToRemove->Destroy();
		}
	}
}

// 非服务器代码条件编译开始（!WITH_SERVER_CODE）
#else // !WITH_SERVER_CODE

// 非服务器构建里的 ServerCreateBots 实现：直接报错
void ULyraBotCreationComponent::ServerCreateBots_Implementation()
{
// ensureMsgf(0, ...)：条件永远假 → 必定打日志
	ensureMsgf(0, TEXT("Bot functions do not exist in LyraClient!"));
}

// 非服务器构建里的 SpawnOneBot 实现：直接报错
void ULyraBotCreationComponent::SpawnOneBot()
{
// ensureMsgf(0, ...)：条件永远假 → 必定打日志
	ensureMsgf(0, TEXT("Bot functions do not exist in LyraClient!"));
}

// 非服务器构建里的 RemoveOneBot 实现：直接报错
void ULyraBotCreationComponent::RemoveOneBot()
{
// ensureMsgf(0, ...)：条件永远假 → 必定打日志
	ensureMsgf(0, TEXT("Bot functions do not exist in LyraClient!"));
}

// 条件编译结束
#endif