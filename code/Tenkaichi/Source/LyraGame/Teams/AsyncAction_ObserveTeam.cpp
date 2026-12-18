// 版权声明：Epic Games 保留所有权利

// 引入 观察队伍异步节点头
#include "Teams/AsyncAction_ObserveTeam.h"

// 引入 队伍代理接口头（S06 第 22 轮已建）
#include "Teams/LyraTeamAgentInterface.h"

// 内联 UHT 生成的反射代码
#include UE_INLINE_GENERATED_CPP_BY_NAME(AsyncAction_ObserveTeam)

// UAsyncAction_ObserveTeam::UAsyncAction_ObserveTeam 的定义
UAsyncAction_ObserveTeam::UAsyncAction_ObserveTeam(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：Super(ObjectInitializer)
	: Super(ObjectInitializer)
{
}

// UAsyncAction_ObserveTeam::ObserveTeam 的定义
UAsyncAction_ObserveTeam* UAsyncAction_ObserveTeam::ObserveTeam(UObject* TeamAgent)
{
	// 返回 InternalObserveTeamChanges(TeamAgent);
	return InternalObserveTeamChanges(TeamAgent);
}

// UAsyncAction_ObserveTeam::InternalObserveTeamChanges 的定义
UAsyncAction_ObserveTeam* UAsyncAction_ObserveTeam::InternalObserveTeamChanges(TScriptInterface<ILyraTeamAgentInterface> TeamActor)
{
	// 定义变量 Action
	UAsyncAction_ObserveTeam* Action = nullptr;

	// 判断：TeamActor != nullptr
	if (TeamActor != nullptr)
	{
		// Action = 赋值
		Action = NewObject<UAsyncAction_ObserveTeam>();
		// Action->TeamInterfacePtr = 赋值
		Action->TeamInterfacePtr = TeamActor;
		// 调用 Action.RegisterWithGameInstance()
		Action->RegisterWithGameInstance(TeamActor.GetObject());
	}

	// 返回 Action;
	return Action;
}

// UAsyncAction_ObserveTeam::SetReadyToDestroy 的定义
void UAsyncAction_ObserveTeam::SetReadyToDestroy()
{
	// Super::SetReadyToDestroy 的定义
	Super::SetReadyToDestroy();

	// 如果被取消，需要解绑所有可能绑过的监听
	if (ILyraTeamAgentInterface* TeamInterface = TeamInterfacePtr.Get())
	{
		// 调用 TeamInterface.GetTeamChangedDelegateChecked()
		TeamInterface->GetTeamChangedDelegateChecked().RemoveAll(this);
	}
}

// UAsyncAction_ObserveTeam::Activate 的定义
void UAsyncAction_ObserveTeam::Activate()
{
	// 定义变量 bCouldSucceed
	bool bCouldSucceed = false;
	// 定义变量 CurrentTeamIndex
	int32 CurrentTeamIndex = INDEX_NONE;

	// 判断：ILyraTeamAgentInterface* TeamInterface = Tea
	if (ILyraTeamAgentInterface* TeamInterface = TeamInterfacePtr.Get())
	{
		// CurrentTeamIndex = 赋值
		CurrentTeamIndex = GenericTeamIdToInteger(TeamInterface->GetGenericTeamId());

		// 调用 TeamInterface.GetTeamChangedDelegateChecked()
		TeamInterface->GetTeamChangedDelegateChecked().AddDynamic(this, &ThisClass::OnWatchedAgentChangedTeam);

		// bCouldSucceed = 赋值
		bCouldSucceed = true;
	}

	// 广播一次，让使用者拿到当前状态
	OnTeamChanged.Broadcast(CurrentTeamIndex != INDEX_NONE, CurrentTeamIndex);

	// 没能绑上委托，以后也不会有更新
	if (!bCouldSucceed)
	{
		// SetReadyToDestroy 函数声明
		SetReadyToDestroy();
	}
}

// UAsyncAction_ObserveTeam::OnWatchedAgentChangedTeam 的定义
void UAsyncAction_ObserveTeam::OnWatchedAgentChangedTeam(UObject* TeamAgent, int32 OldTeam, int32 NewTeam)
{
	// 调用 OnTeamChanged.Broadcast()
	OnTeamChanged.Broadcast(NewTeam != INDEX_NONE, NewTeam);
}
