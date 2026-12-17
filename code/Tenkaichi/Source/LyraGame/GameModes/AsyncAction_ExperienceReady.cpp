// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件（★ 带 GameModes/ 前缀）
#include "GameModes/AsyncAction_ExperienceReady.h"

// 引入引擎头；GEngine 需要
#include "Engine/Engine.h"
// 引入世界头；UWorld 需要
#include "Engine/World.h"
// 引入 Experience 管理器组件头（S08 第 5 轮已建）
#include "GameModes/LyraExperienceManagerComponent.h"
// 引入定时器管理器头；SetTimerForNextTick 需要
#include "TimerManager.h"

// UE5 新特性：内联 UHT 生成的反射代码；参数必须与头文件名一致（不含 .h）
#include UE_INLINE_GENERATED_CPP_BY_NAME(AsyncAction_ExperienceReady)

// 构造函数：由 GENERATED_UCLASS_BODY 自动声明，这里给定义
UAsyncAction_ExperienceReady::UAsyncAction_ExperienceReady(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：转发给父类 UBlueprintAsyncActionBase
	: Super(ObjectInitializer)
{
}

// 静态工厂函数：蓝图调这个创建节点（形参名是 InWorldContextObject，与 .h 里的 WorldContextObject 不同）
UAsyncAction_ExperienceReady* UAsyncAction_ExperienceReady::WaitForExperienceReady(UObject* InWorldContextObject)
{
	// 结果节点，默认空
	UAsyncAction_ExperienceReady* Action = nullptr;

	// 从上下文对象取世界（取不到就打日志并返回空）
	if (UWorld* World = GEngine->GetWorldFromContextObject(InWorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		// 新建异步节点对象
		Action = NewObject<UAsyncAction_ExperienceReady>();
		// 记下弱引用世界
		Action->WorldPtr = World;
		// 注册到游戏实例（★ 父类的方法：让节点跟 GameInstance 生命周期绑定）
		Action->RegisterWithGameInstance(World);
	}

	// 返回节点（可能为空）
	return Action;
}

// 覆写 Activate：节点激活时开始流程
void UAsyncAction_ExperienceReady::Activate()
{
	// 世界还在
	if (UWorld* World = WorldPtr.Get())
	{
		// 游戏状态已经有了
		if (AGameStateBase* GameState = World->GetGameState())
		{
			// 直接进第 2 步
			Step2_ListenToExperienceLoading(GameState);
		}
		// 游戏状态还没有
		else
		{
			// 监听「游戏状态被设置」事件
			World->GameStateSetEvent.AddUObject(this, &ThisClass::Step1_HandleGameStateSet);
		}
	}
	// 世界已经没了
	else
	{
		// 没有世界就永远等不到，直接标为可销毁
		SetReadyToDestroy();
	}
}

// 第 1 步：游戏状态被设置时的回调
void UAsyncAction_ExperienceReady::Step1_HandleGameStateSet(AGameStateBase* GameState)
{
	// 世界还在
	if (UWorld* World = WorldPtr.Get())
	{
		// 解绑本对象的所有监听
		World->GameStateSetEvent.RemoveAll(this);
	}

	// 进第 2 步
	Step2_ListenToExperienceLoading(GameState);
}

// 第 2 步：开始监听 Experience 加载
void UAsyncAction_ExperienceReady::Step2_ListenToExperienceLoading(AGameStateBase* GameState)
{
	// 游戏状态必须非空
	check(GameState);
	// 在游戏状态上找 Experience 管理器组件
	ULyraExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULyraExperienceManagerComponent>();
	// 组件必须存在
	check(ExperienceComponent);

	// Experience 已经加载完毕
	if (ExperienceComponent->IsExperienceLoaded())
	{
		// 取世界
		UWorld* World = GameState->GetWorld();
		// 必须非空
		check(World);

		// Experience 碰巧已经加载好了，但仍要延迟一帧，
		// 以防有人写出「依赖这里总是立刻」的代码
		//@TODO: 考虑对动态生成的东西、或加载界面消失之后不再延迟？
		//@TODO: 也许干脆在 Experience 加载本身注入 0~1 秒随机延迟？
		World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &ThisClass::Step4_BroadcastReady));
	}
	// 还没加载完
	else
	{
		// 注册回调：加载完调 Step3
		ExperienceComponent->CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::Step3_HandleExperienceLoaded));
	}
}

// 第 3 步：Experience 加载完成回调
void UAsyncAction_ExperienceReady::Step3_HandleExperienceLoaded(const ULyraExperienceDefinition* CurrentExperience)
{
	// 直接进第 4 步
	Step4_BroadcastReady();
}

// 第 4 步：广播 OnReady 并标为可销毁
void UAsyncAction_ExperienceReady::Step4_BroadcastReady()
{
	// 广播 OnReady（蓝图绑的事件会被调用）
	OnReady.Broadcast();

	// 标记本节点可销毁
	SetReadyToDestroy();
}