// 版权声明：Epic Games 保留所有权利
// Copyright Epic Games, Inc. All Rights Reserved.

// 引入自己的头文件
#include "LyraExperienceManagerComponent.h"
// 引入世界头；UWorld 需要
#include "Engine/World.h"
// 引入网络头；DOREPLIFETIME 需要
#include "Net/UnrealNetwork.h"
// 引入 Experience 定义头（S08 第 1 轮已建）
#include "LyraExperienceDefinition.h"
// 引入 Experience 动作集合头（S08 第 2 轮已建）
#include "LyraExperienceActionSet.h"
// 引入 Experience 管理器头（S08 第 4 轮已建）
#include "LyraExperienceManager.h"
// 引入 GameFeature 子系统头；UGameFeaturesSubsystem 在这里
#include "GameFeaturesSubsystem.h"
// 引入 Lyra 资产管理器头（S07 第 3 轮已建）
#include "System/LyraAssetManager.h"
// 引入 GameFeature 动作基类头；UGameFeatureAction 在这里
#include "GameFeatureAction.h"
// 引入 GameFeature 子系统设置头；LoadStateClient / LoadStateServer 在这里
#include "GameFeaturesSubsystemSettings.h"
// 引入定时器管理器头；FTimerHandle / GetTimerManager 需要
#include "TimerManager.h"
// 引入本地设置头；ULyraSettingsLocal 在这里
#include "Settings/LyraSettingsLocal.h"
// 引入日志频道头；LogLyraExperience 在这里
#include "LyraLogChannels.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraExperienceManagerComponent)

//@TODO: 异步加载 Experience 定义本身
//@TODO: 异步加载 Experience 定义本身
//@TODO: 显式处理失败情况（进入「已完成但失败」状态，而不是 check 崩溃）
//@TODO: 显式处理失败情况（进入「已完成但失败」状态，而不是 check 崩溃）
//@TODO: 在合适的时机分阶段执行动作，而不是一次全跑
//@TODO: 在合适的时机分阶段执行动作，而不是一次全跑
//@TODO: 支持停用 Experience 并执行卸载动作
//@TODO: 支持停用 Experience 并执行卸载动作
//@TODO: 想一想停用 / 清理对预加载资产意味着什么
//@TODO: 想一想停用 / 清理对预加载资产意味着什么
//@TODO: 处理停用 GameFeature 插件，目前是「泄漏」式地一直开着
//@TODO: 处理停用 GameFeature 插件，目前是「泄漏」式地一直开着
// （客户端从一个 Experience 切到另一个时，其实应当对比需求只卸载一部分，
// （客户端从一个 Experience 切到另一个时，其实应当对比需求只卸载一部分，
// 而不是全卸掉再立刻重新加载）
// 而不是全卸掉再立刻重新加载）
//@TODO: 同时处理内置插件与 URL 插件（找冒号？）
//@TODO: 同时处理内置插件与 URL 插件（找冒号？）
// 命名空间 LyraConsoleVariables：放本文件的两个 cvar 与取值函数
namespace LyraConsoleVariables
{
// 固定延迟秒数（默认 0）
	static float ExperienceLoadRandomDelayMin = 0.0f;
// 注册控制台变量 lyra.chaos.ExperienceDelayLoad.MinSecs
	static FAutoConsoleVariableRef CVarExperienceLoadRandomDelayMin(
// 变量名
		TEXT("lyra.chaos.ExperienceDelayLoad.MinSecs"),
// 绑定的变量
		ExperienceLoadRandomDelayMin,
// 帮助文本（英文保留）
		TEXT("This value (in seconds) will be added as a delay of load completion of the experience (along with the random value lyra.chaos.ExperienceDelayLoad.RandomSecs)"),
// 标志位
		ECVF_Default);

// 随机延迟范围（默认 0）
	static float ExperienceLoadRandomDelayRange = 0.0f;
// 注册控制台变量 lyra.chaos.ExperienceDelayLoad.RandomSecs
	static FAutoConsoleVariableRef CVarExperienceLoadRandomDelayRange(
// 变量名
		TEXT("lyra.chaos.ExperienceDelayLoad.RandomSecs"),
// 绑定的变量
		ExperienceLoadRandomDelayRange,
// 帮助文本（英文保留）
		TEXT("A random amount of time between 0 and this value (in seconds) will be added as a delay of load completion of the experience (along with the fixed value lyra.chaos.ExperienceDelayLoad.MinSecs)"),
// 标志位
		ECVF_Default);

// 取加载延迟时长：固定值 + 随机值，结果不小于 0
	float GetExperienceLoadDelayDuration()
	{
// FMath::Max(0.0f, Min + FRand() * Range)
		// 返回值：固定延迟加随机延迟，且不小于 0
		return FMath::Max(0.0f, ExperienceLoadRandomDelayMin + FMath::FRand() * ExperienceLoadRandomDelayRange);
	}
}

// 构造函数：转发 ObjectInitializer 给父类，并开启网络复制
ULyraExperienceManagerComponent::ULyraExperienceManagerComponent(const FObjectInitializer& ObjectInitializer)
// 初始化列表：转发给父类 UGameStateComponent
	: Super(ObjectInitializer)
{
// 默认开启网络复制
	SetIsReplicatedByDefault(true);
}

// 设置当前 Experience：按主资产 ID 加载出类 → 取 CDO → 开始加载
void ULyraExperienceManagerComponent::SetCurrentExperience(FPrimaryAssetId ExperienceId)
{
// 取资产管理器单例
	ULyraAssetManager& AssetManager = ULyraAssetManager::Get();
// 把主资产 ID 换成软对象路径
	FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(ExperienceId);
// 按路径加载资产并 Cast 成 UClass
	TSubclassOf<ULyraExperienceDefinition> AssetClass = Cast<UClass>(AssetPath.TryLoad());
// 必须能加载到类
	check(AssetClass);
// 取该类的类默认对象（CDO）当 Experience 数据
	const ULyraExperienceDefinition* Experience = GetDefault<ULyraExperienceDefinition>(AssetClass);

// CDO 非空
	check(Experience != nullptr);
// 当前 Experience 必须是空的（只能设一次）
	check(CurrentExperience == nullptr);
// 记下当前 Experience
	CurrentExperience = Experience;
// 开始加载流程
	StartExperienceLoad();
}

// 注册高优先级回调：已加载则立即执行，否则加进委托列表
void ULyraExperienceManagerComponent::CallOrRegister_OnExperienceLoaded_HighPriority(FOnLyraExperienceLoaded::FDelegate&& Delegate)
{
// 已经加载完毕
	if (IsExperienceLoaded())
	{
// 立刻用当前 Experience 执行
		Delegate.Execute(CurrentExperience);
	}
	// 否则
	else
	{
// 还没加载：用 MoveTemp 加进高优先级委托列表
		OnExperienceLoaded_HighPriority.Add(MoveTemp(Delegate));
	}
}

// 注册普通回调：已加载则立即执行，否则加进委托列表
void ULyraExperienceManagerComponent::CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate&& Delegate)
{
// 已经加载完毕
	if (IsExperienceLoaded())
	{
// 立刻用当前 Experience 执行
		Delegate.Execute(CurrentExperience);
	}
	// 否则
	else
	{
// 还没加载：用 MoveTemp 加进普通委托列表
		OnExperienceLoaded.Add(MoveTemp(Delegate));
	}
}

// 注册低优先级回调：已加载则立即执行，否则加进委托列表
void ULyraExperienceManagerComponent::CallOrRegister_OnExperienceLoaded_LowPriority(FOnLyraExperienceLoaded::FDelegate&& Delegate)
{
// 已经加载完毕
	if (IsExperienceLoaded())
	{
// 立刻用当前 Experience 执行
		Delegate.Execute(CurrentExperience);
	}
	// 否则
	else
	{
// 还没加载：用 MoveTemp 加进低优先级委托列表
		OnExperienceLoaded_LowPriority.Add(MoveTemp(Delegate));
	}
}

// 取当前 Experience（未加载完会断言崩溃）
const ULyraExperienceDefinition* ULyraExperienceManagerComponent::GetCurrentExperienceChecked() const
{
// 状态必须是 Loaded
	check(LoadState == ELyraExperienceLoadState::Loaded);
// 当前 Experience 必须非空
	check(CurrentExperience != nullptr);
// 返回当前 Experience
	return CurrentExperience;
}

// 是否已完全加载：状态 Loaded 且当前 Experience 非空
bool ULyraExperienceManagerComponent::IsExperienceLoaded() const
{
// 两个条件都要成立
	return (LoadState == ELyraExperienceLoadState::Loaded) && (CurrentExperience != nullptr);
}

// 复制回调：CurrentExperience 变化时触发
void ULyraExperienceManagerComponent::OnRep_CurrentExperience()
{
// 直接开始加载
	StartExperienceLoad();
}

// 开始加载：收集要加载的资产与 Bundle，异步加载
void ULyraExperienceManagerComponent::StartExperienceLoad()
{
// 当前 Experience 必须非空
	check(CurrentExperience != nullptr);
// 加载状态必须是 Unloaded
	check(LoadState == ELyraExperienceLoadState::Unloaded);

// 打日志：开始加载
	UE_LOG(LogLyraExperience, Log, TEXT("EXPERIENCE: StartExperienceLoad(CurrentExperience = %s, %s)"),
// 实参 1：Experience 的主资产 ID
		*CurrentExperience->GetPrimaryAssetId().ToString(),
// 实参 2：客户端/服务器上下文描述
		*GetClientServerContextString(this));

// 状态切到 Loading
	LoadState = ELyraExperienceLoadState::Loading;

// 取资产管理器单例
	ULyraAssetManager& AssetManager = ULyraAssetManager::Get();

// 要加载的 Bundle 资产集合（主资产 ID）
	TSet<FPrimaryAssetId> BundleAssetList;
// 要加载的原始软路径集合
	TSet<FSoftObjectPath> RawAssetList;

// 把当前 Experience 自己的主资产 ID 加进来
	BundleAssetList.Add(CurrentExperience->GetPrimaryAssetId());
// 遍历所有 ActionSet
	for (const TObjectPtr<ULyraExperienceActionSet>& ActionSet : CurrentExperience->ActionSets)
	{
// ActionSet 非空
		if (ActionSet != nullptr)
		{
// 把 ActionSet 的主资产 ID 也加进来
			BundleAssetList.Add(ActionSet->GetPrimaryAssetId());
		}
	}

// 加载与 Experience 关联的资产
	// 加载与 Experience 关联的资产

// 要加载的 Bundle 名字列表
	TArray<FName> BundlesToLoad;
// 加上 Equipped Bundle（S07 第 3 轮 .h 第 27 行定义）
	BundlesToLoad.Add(FLyraBundles::Equipped);

//@TODO: 把客户端/服务器这套逻辑集中到 LyraAssetManager 里
	//@TODO: 把客户端/服务器这套逻辑集中到 LyraAssetManager 里
// 取拥有者（GameState）的网络模式
	const ENetMode OwnerNetMode = GetOwner()->GetNetMode();
// 编辑器里或非专用服务器 → 要加载客户端资产
	const bool bLoadClient = GIsEditor || (OwnerNetMode != NM_DedicatedServer);
// 编辑器里或非纯客户端 → 要加载服务器资产
	const bool bLoadServer = GIsEditor || (OwnerNetMode != NM_Client);
// 加载客户端 Bundle
	if (bLoadClient)
	{
// 加上 LoadStateClient（GameFeature 子系统的客户端 Bundle 名）
		BundlesToLoad.Add(UGameFeaturesSubsystemSettings::LoadStateClient);
	}
// 加载服务器 Bundle
	if (bLoadServer)
	{
// 加上 LoadStateServer
		BundlesToLoad.Add(UGameFeaturesSubsystemSettings::LoadStateServer);
	}

// Bundle 加载句柄，默认空
	TSharedPtr<FStreamableHandle> BundleLoadHandle = nullptr;
// 有 Bundle 资产才加载
	if (BundleAssetList.Num() > 0)
	{
// 改 Bundle 状态并异步加载（高优先级）
		BundleLoadHandle = AssetManager.ChangeBundleStateForPrimaryAssets(BundleAssetList.Array(), BundlesToLoad, {}, false, FStreamableDelegate(), FStreamableManager::AsyncLoadHighPriority);
	}

// 原始资产加载句柄，默认空
	TSharedPtr<FStreamableHandle> RawLoadHandle = nullptr;
// 有原始资产才加载
	if (RawAssetList.Num() > 0)
	{
// 加载原始资产列表（高优先级）
		RawLoadHandle = AssetManager.LoadAssetList(RawAssetList.Array(), FStreamableDelegate(), FStreamableManager::AsyncLoadHighPriority, TEXT("StartExperienceLoad()"));
	}

// 如果两个异步加载都在跑，把它们合成一个句柄
	// 如果两个异步加载都在跑，把它们合成一个句柄
// 合并后的句柄，默认空
	TSharedPtr<FStreamableHandle> Handle = nullptr;
// 两个句柄都有效
	if (BundleLoadHandle.IsValid() && RawLoadHandle.IsValid())
	{
// CreateCombinedHandle 把多个句柄合成一个
		Handle = AssetManager.GetStreamableManager().CreateCombinedHandle({ BundleLoadHandle, RawLoadHandle });
	}
// 只有一个有效时
	else
	{
// 三目：Bundle 有效就用它，否则用 Raw
		Handle = BundleLoadHandle.IsValid() ? BundleLoadHandle : RawLoadHandle;
	}

// 资产加载完成的委托（绑到 OnExperienceLoadComplete）
	FStreamableDelegate OnAssetsLoadedDelegate = FStreamableDelegate::CreateUObject(this, &ThisClass::OnExperienceLoadComplete);
// 句柄无效或已加载完 → 立刻执行委托
	if (!Handle.IsValid() || Handle->HasLoadCompleted())
	{
		// 资产已经加载过了，立刻调用委托
// 直接执行委托
		FStreamableHandle::ExecuteDelegate(OnAssetsLoadedDelegate);
	}
// 否则绑定完成与取消委托
	else
	{
// 绑定完成委托
		Handle->BindCompleteDelegate(OnAssetsLoadedDelegate);

// 绑定取消委托：lambda 里也执行同一个委托
		Handle->BindCancelDelegate(FStreamableDelegate::CreateLambda([OnAssetsLoadedDelegate]()
			{
// 执行委托（ExecuteIfBound）
				OnAssetsLoadedDelegate.ExecuteIfBound();
// lambda 结束 + BindCancelDelegate 结束
			}));
	}

// 这一组资产只预加载，不阻塞 Experience 开始
	// 这一组资产只预加载，不阻塞 Experience 开始
// 要预加载的资产集合（目前为空）
	TSet<FPrimaryAssetId> PreloadAssetList;
//@TODO: 决定要预加载哪些资产（不阻塞）
	//@TODO: 决定要预加载哪些资产（不阻塞）
// 有预加载资产才调
	if (PreloadAssetList.Num() > 0)
	{
// 改 Bundle 状态（不给回调）
		AssetManager.ChangeBundleStateForPrimaryAssets(PreloadAssetList.Array(), BundlesToLoad, {});
	}
}

// 资产加载完成：收集 GameFeature 插件 URL 并逐个加载激活
void ULyraExperienceManagerComponent::OnExperienceLoadComplete()
{
// 状态必须是 Loading
	check(LoadState == ELyraExperienceLoadState::Loading);
// 当前 Experience 必须非空
	check(CurrentExperience != nullptr);

// 打日志：加载完成
	UE_LOG(LogLyraExperience, Log, TEXT("EXPERIENCE: OnExperienceLoadComplete(CurrentExperience = %s, %s)"),
// 实参 1：Experience 主资产 ID
		*CurrentExperience->GetPrimaryAssetId().ToString(),
// 实参 2：客户端/服务器上下文描述
		*GetClientServerContextString(this));

// 找出 GameFeature 插件的 URL —— 过滤重复项与无效映射
	// 找出 GameFeature 插件的 URL —— 过滤重复项与无效映射
// 清空插件 URL 列表
	GameFeaturePluginURLs.Reset();

// 局部 lambda：收集插件 URL（捕获 this）
	auto CollectGameFeaturePluginURLs = [This=this](const UPrimaryDataAsset* Context, const TArray<FString>& FeaturePluginList)
	{
// 遍历插件名列表
		for (const FString& PluginName : FeaturePluginList)
		{
// 插件 URL（输出参数）
			FString PluginURL;
// 按名字查插件 URL（/*out*/ 是源项目注释，保留）
			if (UGameFeaturesSubsystem::Get().GetPluginURLByName(PluginName, /*out*/ PluginURL))
			{
// 查到就加进列表（AddUnique 去重）
				This->GameFeaturePluginURLs.AddUnique(PluginURL);
			}
// 查不到
			else
			{
// ensureMsgf 打警告：数据配错了，本次忽略
				ensureMsgf(false, TEXT("OnExperienceLoadComplete failed to find plugin URL from PluginName %s for experience %s - fix data, ignoring for this run"), *PluginName, *Context->GetPrimaryAssetId().ToString());
			}
		}

// （下面这段是源项目被注释掉的旧代码，保留原文）
		// 		// Add in our extra plugin
		// 		if (!CurrentPlaylistData->GameFeaturePluginToActivateUntilDownloadedContentIsPresent.IsEmpty())
		// 		{
		// 			FString PluginURL;
		// 			if (UGameFeaturesSubsystem::Get().GetPluginURLByName(CurrentPlaylistData->GameFeaturePluginToActivateUntilDownloadedContentIsPresent, PluginURL))
		// 			{
		// 				GameFeaturePluginURLs.AddUnique(PluginURL);
		// 			}
		// 		}
// lambda 结束
	};

// 先收集 Experience 自己的插件列表
	CollectGameFeaturePluginURLs(CurrentExperience, CurrentExperience->GameFeaturesToEnable);
// 再遍历 ActionSet
	for (const TObjectPtr<ULyraExperienceActionSet>& ActionSet : CurrentExperience->ActionSets)
	{
// ActionSet 非空
		if (ActionSet != nullptr)
		{
// 收集 ActionSet 的插件列表
			CollectGameFeaturePluginURLs(ActionSet, ActionSet->GameFeaturesToEnable);
		}
	}

// 加载并激活这些插件
	// 加载并激活这些插件	
// 要加载的插件数 = URL 列表长度
	NumGameFeaturePluginsLoading = GameFeaturePluginURLs.Num();
// 有插件要加载
	if (NumGameFeaturePluginsLoading > 0)
	{
// 状态切到 LoadingGameFeatures
		LoadState = ELyraExperienceLoadState::LoadingGameFeatures;
// 遍历每个插件 URL
		for (const FString& PluginURL : GameFeaturePluginURLs)
		{
// 通知 ExperienceManager：插件被激活一次（计数 +1）
			ULyraExperienceManager::NotifyOfPluginActivation(PluginURL);
// 让 GameFeature 子系统加载并激活该插件（绑完成回调）
			UGameFeaturesSubsystem::Get().LoadAndActivateGameFeaturePlugin(PluginURL, FGameFeaturePluginLoadComplete::CreateUObject(this, &ThisClass::OnGameFeaturePluginLoadComplete));
		}
	}
// 没有插件要加载
	else
	{
// 直接进入「完整加载完成」
		OnExperienceFullLoadCompleted();
	}
}

// GameFeature 插件加载完成回调
void ULyraExperienceManagerComponent::OnGameFeaturePluginLoadComplete(const UE::GameFeatures::FResult& Result)
{
	// 把「正在加载的插件数」减一
// 正在加载的插件数 -1
	NumGameFeaturePluginsLoading--;

// 归零说明全部插件都好了
	if (NumGameFeaturePluginsLoading == 0)
	{
// 进入「完整加载完成」
		OnExperienceFullLoadCompleted();
	}
}

// 完整加载完成：可选随机延迟 → 执行动作 → 广播三档委托
void ULyraExperienceManagerComponent::OnExperienceFullLoadCompleted()
{
// 状态不能已经是 Loaded
	check(LoadState != ELyraExperienceLoadState::Loaded);

// 可选：插入一个随机延迟（测试用）
	// 可选：插入一个随机延迟（测试用）
// 只有在不是「延迟状态」时才做延迟
	if (LoadState != ELyraExperienceLoadState::LoadingChaosTestingDelay)
	{
// 取延迟时长
		const float DelaySecs = LyraConsoleVariables::GetExperienceLoadDelayDuration();
// 延迟大于 0
		if (DelaySecs > 0.0f)
		{
// 定时器句柄（故意不用成员，用一个局部「哑」句柄）
			FTimerHandle DummyHandle;

// 状态切到 LoadingChaosTestingDelay
			LoadState = ELyraExperienceLoadState::LoadingChaosTestingDelay;
// 用定时器到点再调本函数一次（不循环）
			GetWorld()->GetTimerManager().SetTimer(DummyHandle, this, &ThisClass::OnExperienceFullLoadCompleted, DelaySecs, /*bLooping=*/ false);

// 先返回，等定时器
			return;
		}
	}

// 状态切到 ExecutingActions
	LoadState = ELyraExperienceLoadState::ExecutingActions;

// 执行动作
	// 执行动作
// 激活上下文（GameFeature 动作要用）
	FGameFeatureActivatingContext Context;

// 如果设了世界上下文，就限定到这个世界
	// 如果设了世界上下文，就限定到这个世界
// 从世界取世界上下文
	const FWorldContext* ExistingWorldContext = GEngine->GetWorldContextFromWorld(GetWorld());
// 找到了
	if (ExistingWorldContext)
	{
// 设置必需的上下文句柄
		Context.SetRequiredWorldContextHandle(ExistingWorldContext->ContextHandle);
	}

// 局部 lambda：逐条激活动作
	auto ActivateListOfActions = [&Context](const TArray<UGameFeatureAction*>& ActionList)
	{
// 遍历动作列表
		for (UGameFeatureAction* Action : ActionList)
		{
// 动作非空
			if (Action != nullptr)
			{
//@TODO: 这些函数不接收 World，在客户端/服务器 PIE 里可能有问题
				//@TODO: 这些函数不接收 World，在客户端/服务器 PIE 里可能有问题
// 当前行为与 GameplayTag 等系统一致：加载与注册作用于整个进程，
				// 当前行为与 GameplayTag 等系统一致：加载与注册作用于整个进程，
// 但真正应用到 Actor 上时才限定到具体世界
				// 但真正应用到 Actor 上时才限定到具体世界
// 1. 注册
				Action->OnGameFeatureRegistering();
// 2. 加载
				Action->OnGameFeatureLoading();
// 3. 激活（带上下文）
				Action->OnGameFeatureActivating(Context);
			}
		}
// lambda 结束
	};

// 先执行 Experience 自己的动作
	ActivateListOfActions(CurrentExperience->Actions);
// 再遍历 ActionSet
	for (const TObjectPtr<ULyraExperienceActionSet>& ActionSet : CurrentExperience->ActionSets)
	{
// ActionSet 非空
		if (ActionSet != nullptr)
		{
// 执行 ActionSet 的动作
			ActivateListOfActions(ActionSet->Actions);
		}
	}

// 状态切到 Loaded
	LoadState = ELyraExperienceLoadState::Loaded;

// 广播高优先级委托
	OnExperienceLoaded_HighPriority.Broadcast(CurrentExperience);
// 清空高优先级委托列表
	OnExperienceLoaded_HighPriority.Clear();

// 广播普通委托
	OnExperienceLoaded.Broadcast(CurrentExperience);
// 清空普通委托列表
	OnExperienceLoaded.Clear();

// 广播低优先级委托
	OnExperienceLoaded_LowPriority.Broadcast(CurrentExperience);
// 清空低优先级委托列表
	OnExperienceLoaded_LowPriority.Clear();

// 应用必要的画质设置
	// 应用必要的画质设置
// 非服务器构建才编译
#if !UE_SERVER
// 通知本地设置：Experience 加载完毕
	ULyraSettingsLocal::Get()->OnExperienceLoaded();
// 非服务器条件编译结束
#endif
}

// 单个动作停用完成回调
void ULyraExperienceManagerComponent::OnActionDeactivationCompleted()
{
// 必须在游戏线程里
	check(IsInGameThread());
// 已观察到的暂停者 +1
	++NumObservedPausers;

// 数量相等 → 所有动作都停用完成
	if (NumObservedPausers == NumExpectedPausers)
	{
// 调 OnAllActionsDeactivated
		OnAllActionsDeactivated();
	}
}

// 网络复制属性登记：登记 CurrentExperience
void ULyraExperienceManagerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
// 先调父类
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

// 用 DOREPLIFETIME 登记 CurrentExperience
	DOREPLIFETIME(ThisClass, CurrentExperience);
}

// 结束播放：停用插件 + 停用动作
void ULyraExperienceManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
// 先调父类
	Super::EndPlay(EndPlayReason);

// 停用这个 Experience 加载的 GameFeature 插件
	// 停用这个 Experience 加载的 GameFeature 插件
//@TODO: 这里也应该按先进后出处理
	//@TODO: 这里也应该按先进后出处理
// 遍历所有插件 URL
	for (const FString& PluginURL : GameFeaturePluginURLs)
	{
// 只有最后一个请求者才允许停用
		if (ULyraExperienceManager::RequestToDeactivatePlugin(PluginURL))
		{
// 让 GameFeature 子系统停用该插件
			UGameFeaturesSubsystem::Get().DeactivateGameFeaturePlugin(PluginURL);
		}
	}

//@TODO: 也要妥善处理「部分加载」的状态
	//@TODO: 也要妥善处理「部分加载」的状态
// 只有处于 Loaded 才需要停用动作
	if (LoadState == ELyraExperienceLoadState::Loaded)
	{
// 状态切到 Deactivating
		LoadState = ELyraExperienceLoadState::Deactivating;

// 确保不会「提早」完成转换：先把预期暂停者设成 -1（不可能相等）
		// 确保不会「提早」完成转换：先把预期暂停者设成 -1（不可能相等）
		// 预期暂停者置为 -1，不可能与已观察数相等
		NumExpectedPausers = INDEX_NONE;
// 已观察到的清零
		NumObservedPausers = 0;

// 停用并卸载动作
		// 停用并卸载动作
// 停用上下文：回调里调 OnActionDeactivationCompleted
		FGameFeatureDeactivatingContext Context(TEXT(""), [this](FStringView) { this->OnActionDeactivationCompleted(); });

// 从世界取世界上下文
		const FWorldContext* ExistingWorldContext = GEngine->GetWorldContextFromWorld(GetWorld());
// 找到了
		if (ExistingWorldContext)
		{
// 设置必需的上下文句柄
			Context.SetRequiredWorldContextHandle(ExistingWorldContext->ContextHandle);
		}

// 局部 lambda：逐条停用动作
		auto DeactivateListOfActions = [&Context](const TArray<UGameFeatureAction*>& ActionList)
		{
// 遍历动作列表
			for (UGameFeatureAction* Action : ActionList)
			{
// 动作非空
				if (Action)
				{
// 1. 停用
					Action->OnGameFeatureDeactivating(Context);
// 2. 注销
					Action->OnGameFeatureUnregistering();
				}
			}
// lambda 结束
		};

// 先停用 Experience 自己的动作
		DeactivateListOfActions(CurrentExperience->Actions);
// 再遍历 ActionSet
		for (const TObjectPtr<ULyraExperienceActionSet>& ActionSet : CurrentExperience->ActionSets)
		{
// ActionSet 非空
			if (ActionSet != nullptr)
			{
// 停用 ActionSet 的动作
				DeactivateListOfActions(ActionSet->Actions);
			}
		}

// 取预期的暂停者数量
		NumExpectedPausers = Context.GetNumPausers();

// 有异步停用的动作
		if (NumExpectedPausers > 0)
		{
// 打错误日志（Lyra 还不支持异步停用）
			UE_LOG(LogLyraExperience, Error, TEXT("Actions that have asynchronous deactivation aren't fully supported yet in Lyra experiences"));
		}

// 数量相等 → 所有动作都停用完成
		if (NumExpectedPausers == NumObservedPausers)
		{
// 调 OnAllActionsDeactivated
			OnAllActionsDeactivated();
		}
	}
}

// 是否显示加载界面：只要还在加载就显示
bool ULyraExperienceManagerComponent::ShouldShowLoadingScreen(FString& OutReason) const
{
// 状态不是 Loaded
	if (LoadState != ELyraExperienceLoadState::Loaded)
	{
// 原因文本
		OutReason = TEXT("Experience still loading");
// 显示加载界面
		return true;
	}
// 已加载完
	else
	{
// 不显示
		return false;
	}
}

// 所有动作都停用完成：复位状态
void ULyraExperienceManagerComponent::OnAllActionsDeactivated()
{
//@TODO: 其实只是停用了，并没有完全卸载……
	//@TODO: 其实只是停用了，并没有完全卸载……
// 状态复位到 Unloaded
	LoadState = ELyraExperienceLoadState::Unloaded;
// 当前 Experience 清空
	CurrentExperience = nullptr;
//@TODO: GEngine->ForceGarbageCollection(true);
	//@TODO: GEngine->ForceGarbageCollection(true);
}