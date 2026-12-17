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