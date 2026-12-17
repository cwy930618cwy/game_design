# 05 — `GameModes\LyraExperienceManagerComponent.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceManagerComponent.h`（**102 行**）+ `.cpp`（**467 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\GameModes\LyraExperienceManagerComponent.h` + `.cpp`
> **用法**：照下面逐行敲，**注释行整行 `//` 都不要抄**（`/** */` 块注释已译中文，`/**` `*/` 保留）。
> ⚠️ **S08 第 5 轮 —— S08 最重的一轮**（`.h` 102 + `.cpp` 467 = **569 行**）。
> ⚠️ **源文件 `.cpp` 第 261 行行尾有一个 Tab**（注释版第 409 行）—— 源项目原文。
> ⚠️ 按你要求：**只出两件**（总 md + 复制文件 md），**无 json**。

---

## 一、`LyraExperienceManagerComponent.h`（102 行代码 / 150 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入游戏状态组件头；UGameStateComponent（本类的父类）在这里
#include "Components/GameStateComponent.h"
// 引入加载流程接口头；ILoadingProcessInterface 在这里
#include "LoadingProcessInterface.h"

// UHT 生成的反射代码；★ 必须是最后一个 include，名字与本 .h 同名
#include "LyraExperienceManagerComponent.generated.h"

// 前置声明 GameFeatures 命名空间下的结果结构体；第 73 行的形参类型
namespace UE::GameFeatures { struct FResult; }

// 前置声明 Experience 定义；第 14 / 81 行的类型
class ULyraExperienceDefinition;

// 声明多播委托：参数是 const ULyraExperienceDefinition*（/*Experience*/ 是源项目参数名注释，保留）
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLyraExperienceLoaded, const ULyraExperienceDefinition* /*Experience*/);

// 声明 Experience 加载状态枚举（纯 C++，不是 UENUM）
enum class ELyraExperienceLoadState
{
// 未加载
	Unloaded,
// 加载中
	Loading,
// 正在加载 GameFeature 插件
	LoadingGameFeatures,
// 混沌测试用的加载延迟
	LoadingChaosTestingDelay,
// 正在执行动作
	ExecutingActions,
// 加载完毕
	Loaded,
// 正在停用（无尾逗号：最后一个值）
	Deactivating
};

// 声明为 UCLASS；★ 空括号
UCLASS()
// 继承游戏状态组件 + 实现加载流程接口；★ final 不许再派生
class ULyraExperienceManagerComponent final : public UGameStateComponent, public ILoadingProcessInterface
{
// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:

// 构造函数声明；形参带默认值 = FObjectInitializer::Get()
	ULyraExperienceManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~UActorComponent 接口
// 覆写：结束播放时的清理
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~UActorComponent 接口结束

	//~ILoadingProcessInterface 接口
// 覆写：是否显示加载界面（OutReason 带原因）
	virtual bool ShouldShowLoadingScreen(FString& OutReason) const override;
	//~ILoadingProcessInterface 接口结束

	// 尝试设置当前 Experience（UI 用的或玩法用的）
// 尝试设置当前 Experience（UI 或玩法用）
	void SetCurrentExperience(FPrimaryAssetId ExperienceId);

	// 确保 Experience 加载完毕后会调用一次这个委托，
	// 并且比其它委托更早调用。
	// 不过，如果 Experience 已经加载完毕，则立刻调用这个委托。
// 注册高优先级回调：加载完先调它，已加载则立即调
	void CallOrRegister_OnExperienceLoaded_HighPriority(FOnLyraExperienceLoaded::FDelegate&& Delegate);

	// 确保 Experience 加载完毕后会调用一次这个委托
	// 如果 Experience 已经加载完毕，则立刻调用这个委托
// 注册普通回调：加载完调它，已加载则立即调
	void CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate&& Delegate);

	// 确保 Experience 加载完毕后会调用一次这个委托
	// 如果 Experience 已经加载完毕，则立刻调用这个委托
// 注册低优先级回调：加载完最后调它，已加载则立即调
	void CallOrRegister_OnExperienceLoaded_LowPriority(FOnLyraExperienceLoaded::FDelegate&& Delegate);

	// 如果 Experience 已完全加载，则返回它，否则断言
	// （也就是：你调用得太早了）
// 取当前 Experience（未加载完会断言）
	const ULyraExperienceDefinition* GetCurrentExperienceChecked() const;

	// 返回 true 表示 Experience 已完全加载
// 是否已完全加载（状态 Loaded 且当前 Experience 非空）
	bool IsExperienceLoaded() const;

// 访问修饰符 private
private:
// 反射标记：这是网络复制用的回调
	UFUNCTION()
// 复制回调：CurrentExperience 复制过来时触发
	void OnRep_CurrentExperience();

// 开始加载 Experience
	void StartExperienceLoad();
// Experience 的资产加载完成
	void OnExperienceLoadComplete();
// GameFeature 插件加载完成的回调
	void OnGameFeaturePluginLoadComplete(const UE::GameFeatures::FResult& Result);
// Experience 的完整加载完成
	void OnExperienceFullLoadCompleted();

// 单个动作停用完成
	void OnActionDeactivationCompleted();
// 所有动作都停用完成
	void OnAllActionsDeactivated();

// 访问修饰符 private（第二次出现 —— 源项目原文）
private:
// 网络复制：值变化时调 OnRep_CurrentExperience
	UPROPERTY(ReplicatedUsing=OnRep_CurrentExperience)
// 当前 Experience（指向 const 对象）
	TObjectPtr<const ULyraExperienceDefinition> CurrentExperience;

// 当前加载状态（默认 Unloaded）
	ELyraExperienceLoadState LoadState = ELyraExperienceLoadState::Unloaded;

// 仍在加载的 GameFeature 插件数
	int32 NumGameFeaturePluginsLoading = 0;
// 要加载的 GameFeature 插件 URL 列表
	TArray<FString> GameFeaturePluginURLs;

// 已观察到的暂停者数量
	int32 NumObservedPausers = 0;
// 预期的暂停者数量
	int32 NumExpectedPausers = 0;

	/**
	 * Experience 加载完毕时调用的委托，比其它委托更早
	 * （例如：为正式玩法做准备的子系统）
	 */
// 高优先级委托（Experience 加载完毕时调用）
	FOnLyraExperienceLoaded OnExperienceLoaded_HighPriority;

	/** Experience 加载完毕时调用的委托 */
// 普通委托（Experience 加载完毕时调用）
	FOnLyraExperienceLoaded OnExperienceLoaded;

	/** Experience 加载完毕时调用的委托 */
// 低优先级委托（Experience 加载完毕时调用）
	FOnLyraExperienceLoaded OnExperienceLoaded_LowPriority;
};
```

---

## 二、`LyraExperienceManagerComponent.cpp`（467 行代码 / 720 行含注释）

```cpp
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
```
---

## 本段新元素

### ① `namespace UE::GameFeatures { struct FResult; }`（`.h` 第 10 行）★

```cpp
namespace UE::GameFeatures { struct FResult; }
```

```text
★ 全工程第一次出现「嵌套命名空间 + 一行前置声明结构体」

├─ 意思：在 UE::GameFeatures 命名空间里前置声明 FResult 结构体
├─ 为什么需要前置声明：第 73 行 OnGameFeaturePluginLoadComplete(const UE::GameFeatures::FResult& Result)
│   只用了它的引用，不需要完整定义
├─ ★ 写法是「单行」：namespace X::Y { struct Z; } —— 源项目原文（平时没人这么写）
└─ ★ C++17 的嵌套命名空间语法（UE::GameFeatures 而不是 UE { namespace GameFeatures { ... } }）
```

### ② `DECLARE_MULTICAST_DELEGATE_OneParam`（`.h` 第 14 行）★

```cpp
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLyraExperienceLoaded, const ULyraExperienceDefinition* /*Experience*/);
```

```text
★ 全工程第一次出现「多播委托」宏

├─ 第一实参 FOnLyraExperienceLoaded：委托类型名
├─ 第二实参：参数类型 const ULyraExperienceDefinition*
├─ /*Experience*/ 是源项目原文（参数名注释，保留；已按铁律不改）
├─ 用法：
│   ├─ 签名：FOnLyraExperienceLoaded::FDelegate （见第 50 / 54 / 58 行形参）
│   ├─ 加回调：Delegate.Add(MoveTemp(Delegate))（.h 里是 Add；.cpp 第 78 行）
│   ├─ 广播：Broadcast(CurrentExperience)（.cpp 第 347 / 350 / 353 行）
│   └─ 清空：Clear()（.cpp 第 348 / 351 / 354 行）
└─ ★ 对比单播 DECLARE_DELEGATE_OneParam（S07 01 号）：
   多播可以 Add 很多个回调，Broadcast 全部调一遍
```

### ③ `enum class ELyraExperienceLoadState`（`.h` 第 16~25 行）★

```cpp
enum class ELyraExperienceLoadState
{
	Unloaded,
	Loading,
	LoadingGameFeatures,
	LoadingChaosTestingDelay,
	ExecutingActions,
	Loaded,
	Deactivating
};
```

```text
★ 7 个状态的加载状态机（纯 C++ enum class，不是 UENUM）

加载流程状态迁移：
Unloaded → Loading → LoadingGameFeatures → LoadingChaosTestingDelay → ExecutingActions → Loaded
                                ↘（没有插件时直接）ExecutingActions
Loaded → Deactivating → Unloaded

├─ ★ 第 24 行 Deactivating 后**没有尾逗号**（最后一个值）
├─ ★ 与 S07 02 号的 ELyraEditorLoadMode 同款写法（纯 enum class）
└─ 字段 LoadState 默认值 = Unloaded（.h 第 83 行）
```

### ④ `class ULyraExperienceManagerComponent final : public UGameStateComponent, public ILoadingProcessInterface`（`.h` 第 28 行）★

```cpp
class ULyraExperienceManagerComponent final : public UGameStateComponent, public ILoadingProcessInterface
```

```text
★ 全工程第一次出现 final 关键字 + 多继承（一个类 + 一个接口）

├─ final：不许再派生子类
├─ 多继承：先继承 UGameStateComponent（父类），再实现 ILoadingProcessInterface（接口）
├─ ★ 注意 UCLASS() 在第 27 行是**空括号**（无任何说明符）
├─ ★ 接口 ILoadingProcessInterface 在 .h 第 6 行 include，实现两个 override：
│   ├─ ShouldShowLoadingScreen(FString& OutReason) const（.h 第 41 行）
│   └─ 实现：.cpp 第 447~458 行
└─ ★ 该类没有 LYRAGAME_API（照抄）
```

### ⑤ 三档 `CallOrRegister_OnExperienceLoaded*`（`.h` 50 / 54 / 58 行 / `.cpp` 70~104）

```cpp
if (IsExperienceLoaded())
{
	Delegate.Execute(CurrentExperience);
}
else
{
	OnExperienceLoaded_HighPriority.Add(MoveTemp(Delegate));
}
```

```text
★ 三个函数体完全同款（只换委托成员）：

| 函数 | 委托成员 |
|---|---|
| CallOrRegister_OnExperienceLoaded_HighPriority | OnExperienceLoaded_HighPriority |
| CallOrRegister_OnExperienceLoaded | OnExperienceLoaded |
| CallOrRegister_OnExperienceLoaded_LowPriority | OnExperienceLoaded_LowPriority |

├─ 形参 FOnLyraExperienceLoaded::FDelegate&& Delegate（右值引用）
├─ 已加载 → Delegate.Execute(CurrentExperience) 立即执行
├─ 没加载 → OnExperienceLoaded*.Add(MoveTemp(Delegate)) 存起来
├─ ★ MoveTemp(Delegate)：把委托搬进数组（零拷贝）
└─ ★ .cpp 第 74 / 86 / 98 行用的是 Execute（注意：Delegate.Execute 不是 ExecuteIfBound）
```

### ⑥ `SetCurrentExperience`（`.cpp` 56~68）★

```cpp
ULyraAssetManager& AssetManager = ULyraAssetManager::Get();
FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(ExperienceId);
TSubclassOf<ULyraExperienceDefinition> AssetClass = Cast<UClass>(AssetPath.TryLoad());
check(AssetClass);
const ULyraExperienceDefinition* Experience = GetDefault<ULyraExperienceDefinition>(AssetClass);
check(Experience != nullptr);
check(CurrentExperience == nullptr);
CurrentExperience = Experience;
StartExperienceLoad();
```

```text
├─ GetPrimaryAssetPath(id) → FSoftObjectPath（S07 03 号 AssetManager 的接口）
├─ AssetPath.TryLoad() 同步加载 → Cast<UClass> → TSubclassOf<ULyraExperienceDefinition>
├─ ★ GetDefault<T>(类) 取 CDO（类默认对象）—— Experience 是数据资产，直接用 CDO
├─ 三个 check 连写：AssetClass 非空 / Experience 非空 / CurrentExperience 为空
└─ 最后一句 StartExperienceLoad() 开始真正加载
```

### ⑦ `namespace LyraConsoleVariables`（`.cpp` 28~48）

```cpp
static float ExperienceLoadRandomDelayMin = 0.0f;
static FAutoConsoleVariableRef CVarExperienceLoadRandomDelayMin(
	TEXT("lyra.chaos.ExperienceDelayLoad.MinSecs"), ExperienceLoadRandomDelayMin,
	TEXT("..."), ECVF_Default);
...
float GetExperienceLoadDelayDuration()
{
	return FMath::Max(0.0f, ExperienceLoadRandomDelayMin + FMath::FRand() * ExperienceLoadRandomDelayRange);
}
```

```text
├─ 2 个 FAutoConsoleVariableRef（与 S07 06 号的 namespace Lyra 同款）
├─ 1 个普通函数 GetExperienceLoadDelayDuration()
├─ ★ FMath::FRand() 取 0~1 随机浮点数
└─ ★ 用途：测试用的「延迟加载」开关（两个 cvar 默认都是 0）
```

### ⑧ `GetLifetimeReplicatedProps` + `DOREPLIFETIME`（`.cpp` 373~378）★

```cpp
void ULyraExperienceManagerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, CurrentExperience);
}
```

```text
★ 全工程第一次出现「网络复制」三件套：

| 位置 | 内容 |
|---|---|
| `.h` 80 行 | `UPROPERTY(ReplicatedUsing=OnRep_CurrentExperience)` |
| `.h` 68 行 | `UFUNCTION()` 包着 `void OnRep_CurrentExperience();` |
| `.cpp` 377 行 | `DOREPLIFETIME(ThisClass, CurrentExperience);` |
| `.cpp` 53 行 | 构造函数里 `SetIsReplicatedByDefault(true);` |

├─ ★ `DOREPLIFETIME` 宏在 Net/UnrealNetwork.h（.cpp 第 5 行 include）
├─ ★ 注意 .h 第 80 行的 `=` 两边**没有空格**：`ReplicatedUsing=OnRep_CurrentExperience`
└─ ★ ThisClass 是 UE 的宏，等于当前类名（ULyraExperienceManagerComponent）
```

### ⑨ `ChangeBundleStateForPrimaryAssets` / `CreateCombinedHandle`（`.cpp` 169 / 182）

```cpp
BundleLoadHandle = AssetManager.ChangeBundleStateForPrimaryAssets(BundleAssetList.Array(), BundlesToLoad, {}, false, FStreamableDelegate(), FStreamableManager::AsyncLoadHighPriority);

Handle = AssetManager.GetStreamableManager().CreateCombinedHandle({ BundleLoadHandle, RawLoadHandle });
```

```text
├─ ChangeBundleStateForPrimaryAssets：按主资产 ID + Bundle 名列表异步加载
│   ★ 实参里有 `{}`（空初始化列表）和 `FStreamableDelegate()`（空委托）
├─ ★ CreateCombinedHandle({ A, B })：把两个句柄合成一个（初始化列表作为实参）
├─ 第 189 行 `FStreamableDelegate::CreateUObject(this, &ThisClass::OnExperienceLoadComplete)`
│   ★ `&ThisClass::` 而不是 `&ULyraExperienceManagerComponent::` —— 源项目原文
└─ 第 199 行 `BindCancelDelegate(FStreamableDelegate::CreateLambda([...](){ ... }))`
    ★ Cancel 委托也用 CreateLambda，里面再调同一个委托
```

### ⑩ `Ensure` / `ensureMsgf` / `AddUnique` / `Reset`（`.cpp` 224~237）

```cpp
GameFeaturePluginURLs.Reset();
...
auto CollectGameFeaturePluginURLs = [This=this](const UPrimaryDataAsset* Context, const TArray<FString>& FeaturePluginList)
{
	for (const FString& PluginName : FeaturePluginList)
	{
		FString PluginURL;
		if (UGameFeaturesSubsystem::Get().GetPluginURLByName(PluginName, /*out*/ PluginURL))
		{
			This->GameFeaturePluginURLs.AddUnique(PluginURL);
		}
		else
		{
			ensureMsgf(false, TEXT("OnExperienceLoadComplete failed to find plugin URL ..."));
		}
	}
};
```

```text
★ lambda 捕获写法 `[This=this]` —— ★ 初始化捕获 + 新名字（C++14）
├─ ★ 为什么用 This=this 而不是 [this]：Epic 的惯例（防止误用 this 之外的变量）
├─ Reset()：清空数组（容量保留）
├─ AddUnique：去重添加
├─ ensureMsgf(false, ...)：条件永远假 → 必定打日志（带格式化消息）
├─ ★ 第 231 行 `/*out*/ PluginURL` 是源项目原文的「出参提示」注释，保留
└─ ★ 第 241~249 行是源项目**被注释掉的旧代码**（`// ` 开头，逐行保留）
```

### ⑪ `GetWorld()->GetTimerManager().SetTimer(...)`（`.cpp` 302）

```cpp
FTimerHandle DummyHandle;
LoadState = ELyraExperienceLoadState::LoadingChaosTestingDelay;
GetWorld()->GetTimerManager().SetTimer(DummyHandle, this, &ThisClass::OnExperienceFullLoadCompleted, DelaySecs, /*bLooping=*/ false);
return;
```

```text
├─ FTimerHandle DummyHandle：局部变量（★ 故意不用成员，用完即弃）
├─ SetTimer(句柄, 对象, 成员函数指针, 延迟秒数, 是否循环)
├─ ★ `/*bLooping=*/` 是源项目原文的参数名注释，保留
├─ 设定之后 return —— 到点再调 OnExperienceFullLoadCompleted 一次
└─ ★ 状态机在这里「暂停」一拍（LoadingChaosTestingDelay）
```

### ⑫ `FGameFeatureActivatingContext` / `FGameFeatureDeactivatingContext`（`.cpp` 311 / 404）★

```cpp
FGameFeatureActivatingContext Context;
...
const FWorldContext* ExistingWorldContext = GEngine->GetWorldContextFromWorld(GetWorld());
if (ExistingWorldContext)
{
	Context.SetRequiredWorldContextHandle(ExistingWorldContext->ContextHandle);
}
...
Action->OnGameFeatureRegistering();
Action->OnGameFeatureLoading();
Action->OnGameFeatureActivating(Context);
```

```text
★ GameFeature 动作的生命周期（激活顺序）：

| 顺序 | 调用 | 行 |
|---|---|---|
| 1 | OnGameFeatureRegistering() | 329 |
| 2 | OnGameFeatureLoading() | 330 |
| 3 | OnGameFeatureActivating(Context) | 331 |

停用顺序（.cpp 418~419）：
| 1 | OnGameFeatureDeactivating(Context) | 418 |
| 2 | OnGameFeatureUnregistering() | 419 |

├─ ★ `.cpp` 404 的 FGameFeatureDeactivatingContext 构造：`FGameFeatureDeactivatingContext Context(TEXT(""), [this](FStringView) { this->OnActionDeactivationCompleted(); });`
│   —— 三实参：前缀字符串(TEXT("")) + lambda
├─ ★ `SetRequiredWorldContextHandle(ExistingWorldContext->ContextHandle)` 把激活限定到当前世界
└─ ★ 局部 lambda `ActivateListOfActions` / `DeactivateListOfActions` 各包一层循环
```

### ⑬ 三个 `OnExperienceLoaded*` 广播 + `Clear()`（`.cpp` 345~354）

```cpp
LoadState = ELyraExperienceLoadState::Loaded;

OnExperienceLoaded_HighPriority.Broadcast(CurrentExperience);
OnExperienceLoaded_HighPriority.Clear();

OnExperienceLoaded.Broadcast(CurrentExperience);
OnExperienceLoaded.Clear();

OnExperienceLoaded_LowPriority.Broadcast(CurrentExperience);
OnExperienceLoaded_LowPriority.Clear();
```

```text
├─ 顺序：高优先级 → 普通 → 低优先级（三档依次广播）
├─ 每档广播完立刻 Clear()（一次性调用，用完清空）
├─ ★ 这就是「优先顺序」的实现：先 Broadcast 谁，谁就先收到
└─ ★ 状态先切 Loaded 再广播（让回调里 IsExperienceLoaded() 返回 true）
```

### ⑭ `#if !UE_SERVER`（`.cpp` 357~359）

```cpp
#if !UE_SERVER
	ULyraSettingsLocal::Get()->OnExperienceLoaded();
#endif
```

```text
├─ ★ 全工程第一次出现 `!UE_SERVER`（取反的服务器宏）
├─ 语义：只有**非服务器**构建才编译 → 服务器不需要画质设置
├─ ULyraSettingsLocal::Get() 取本地设置单例（.cpp 第 14 行 include）
└─ ★ 与 #if WITH_EDITOR / #if UE_WITH_DTLS 同类（条件编译）
```

### ⑮ `EndPlay` 里的「停用流程」（`.cpp` 380~445）

```cpp
Super::EndPlay(EndPlayReason);

for (const FString& PluginURL : GameFeaturePluginURLs)
{
	if (ULyraExperienceManager::RequestToDeactivatePlugin(PluginURL))
	{
		UGameFeaturesSubsystem::Get().DeactivateGameFeaturePlugin(PluginURL);
	}
}

if (LoadState == ELyraExperienceLoadState::Loaded)
{
	LoadState = ELyraExperienceLoadState::Deactivating;
	NumExpectedPausers = INDEX_NONE;
	NumObservedPausers = 0;
	FGameFeatureDeactivatingContext Context(TEXT(""), [this](FStringView) { this->OnActionDeactivationCompleted(); });
	...
	NumExpectedPausers = Context.GetNumPausers();
	if (NumExpectedPausers > 0)
	{
		UE_LOG(LogLyraExperience, Error, TEXT("Actions that have asynchronous deactivation aren't fully supported yet in Lyra experiences"));
	}
	if (NumExpectedPausers == NumObservedPausers)
	{
		OnAllActionsDeactivated();
	}
}
```

```text
★ 三件事：
├─ 1. 停用插件（调 S08 04 号 ULyraExperienceManager::RequestToDeactivatePlugin）
├─ 2. 状态 Loaded → Deactivating；NumExpectedPausers = INDEX_NONE（防止过早完成）
├─ 3. 执行所有动作的停用（DeactivateListOfActions），再比对 预期/已观察 暂停者数
└─ ★ `INDEX_NONE` = -1（UE 的「无效索引」常量）
★ `.cpp` 437 行 Error 日志的英文保留（TEXT() 里不翻译）
```

### ⑯ `OnAllActionsDeactivated`（`.cpp` 460~466）

```cpp
LoadState = ELyraExperienceLoadState::Unloaded;
CurrentExperience = nullptr;
//@TODO:	GEngine->ForceGarbageCollection(true);
```

```text
├─ 状态回到 Unloaded、当前 Experience 清空
├─ ★ 第 465 行是源项目被注释掉的代码（`//@TODO:` 开头），保留
└─ ★ 至此整个加载 → 停用闭环完成
```

---

## 敲完自查

> 下表「第 N 行」均指**源码行号**（不含注释）；注释版行号见上方代码块。

| 检查项 | 正确结果 |
|---|---|
| `.h` 行数 | 代码 102 行 / 含注释 150 行 |
| `.cpp` 行数 | 代码 467 行 / 含注释 720 行 |
| `.h` 第 10 行 | `namespace UE::GameFeatures { struct FResult; }` ★ 一行写法 |
| `.h` 第 14 行 | `DECLARE_MULTICAST_DELEGATE_OneParam(FOnLyraExperienceLoaded, const ULyraExperienceDefinition* /*Experience*/);` |
| `.h` 第 16~25 行 | `enum class ELyraExperienceLoadState`（7 个值，**最后一个无尾逗号**） |
| `.h` 第 27 行 | `UCLASS()` —— 空括号 |
| `.h` 第 28 行 | `class ULyraExperienceManagerComponent final : public UGameStateComponent, public ILoadingProcessInterface` ★ **final** + 多继承 |
| `.h` 第 34 行 | 构造函数带默认值 `= FObjectInitializer::Get()` |
| `.h` 第 50 / 54 / 58 行 | 三个 `CallOrRegister_OnExperienceLoaded*`，形参都是 `FOnLyraExperienceLoaded::FDelegate&&` |
| `.h` 第 68 行 | `UFUNCTION()` 包着 `OnRep_CurrentExperience()` |
| `.h` 第 80 行 | `UPROPERTY(ReplicatedUsing=OnRep_CurrentExperience)` —— **等号两边无空格** |
| `.h` 第 79 行 | `private:` 出现**两次**（第 67 行与第 79 行） |
| `.h` 第 91~94 行 | 4 行块注释已译中文（`/**` … `*/`） |
| `.cpp` 第 19~27 行 | 9 行 `//@TODO:`（源项目原文，已译中文） |
| `.cpp` 第 28 行 | `namespace LyraConsoleVariables`（2 个 `FAutoConsoleVariableRef` + 1 个函数） |
| `.cpp` 第 53 行 | `SetIsReplicatedByDefault(true);` |
| `.cpp` 第 226 行 | `auto CollectGameFeaturePluginURLs = [This=this](...)` ★ **`[This=this]`** |
| `.cpp` 第 231 行 | `GetPluginURLByName(PluginName, /*out*/ PluginURL)` —— `/*out*/` 保留 |
| 源 `.cpp` **第 261 行** | 行尾有一个 **Tab**（注释版第 409 行 `// 加载并激活这些插件\t`）★ |
| `.cpp` 第 314 / 406 行 | `GEngine->GetWorldContextFromWorld(GetWorld())` |
| `.cpp` 第 377 行 | `DOREPLIFETIME(ThisClass, CurrentExperience);` |
| `.cpp` 第 400 行 | `NumExpectedPausers = INDEX_NONE;` |
| `.cpp` 第 404 行 | `FGameFeatureDeactivatingContext Context(TEXT(""), [this](FStringView) { this->OnActionDeactivationCompleted(); });` |
| `.cpp` 第 357~359 行 | `#if !UE_SERVER` … `#endif`（顶格） |

---

## 源码依据

- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceManagerComponent.h:1-102`
- `E:\ue5\LyraStarterGame\Source\LyraGame\GameModes\LyraExperienceManagerComponent.cpp:1-467`
- `DECLARE_MULTICAST_DELEGATE_OneParam`：`Delegates/DelegateCombinations.h`
- `UGameStateComponent`：`Components/GameStateComponent.h`
- `ILoadingProcessInterface`：`LoadingProcessInterface.h`（CommonLoadingScreen 插件）
- `UGameFeaturesSubsystem` / `FGameFeatureActivatingContext`：`GameFeaturesSubsystem.h` / `GameFeatureAction.h`
- `DOREPLIFETIME`：`Net/UnrealNetwork.h`
- `ULyraSettingsLocal`：`Settings/LyraSettingsLocal.h`（**S04/S19 相关**）