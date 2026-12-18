# 08 — `Teams\AsyncAction_ObserveTeam.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\AsyncAction_ObserveTeam.h`（**30 行**）+ `.cpp`（**50 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\AsyncAction_ObserveTeam.h` + `.cpp`
> **本文件已由 AI 直接写入 `Source\LyraGame\Teams\`**（用户 2026-12-17 授权），与磁盘内容一致。

---

## 一、`AsyncAction_ObserveTeam.h`（30 行代码 / 73 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入 可取消异步动作头
#include "Engine/CancellableAsyncAction.h"
// 引入 脚本接口头
#include "UObject/ScriptInterface.h"
// 引入 弱接口指针头
#include "UObject/WeakInterfacePtr.h"

// UHT 生成的反射代码；必须是最后一个 include
#include "AsyncAction_ObserveTeam.generated.h"

// 前置声明 class ILyraTeamAgentInterface
class ILyraTeamAgentInterface;
// 前置声明 struct FFrame
struct FFrame;

// 声明动态委托类型
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FTeamObservedAsyncDelegate, bool, bTeamSet, int32, TeamId);

/**
 * 观察指定对象的队伍变化
 */
UCLASS()
// 继承可取消异步动作 UCancellableAsyncAction
class UAsyncAction_ObserveTeam : public UCancellableAsyncAction
{
	// UHT 生成的样板代码
	GENERATED_UCLASS_BODY()

// 访问修饰符 public
public:
	// 观察指定队伍代理的队伍变化
	// - 会立刻触发一次，给出当前队伍归属
	// - 对任何可能属于队伍的对象（实现了 ILyraTeamAgentInterface），
	//   还会监听以后队伍归属的变化
	UFUNCTION(BlueprintCallable, meta=(BlueprintInternalUseOnly="true", Keywords="Watch"))
	// ObserveTeam 函数声明
	static UAsyncAction_ObserveTeam* ObserveTeam(UObject* TeamAgent);

	// ~UBlueprintAsyncActionBase 接口
	// Activate 函数声明
	virtual void Activate() override;
	// SetReadyToDestroy 函数声明
	virtual void SetReadyToDestroy() override;
	// ~UBlueprintAsyncActionBase 接口结束

// 访问修饰符 public
public:
	// 队伍被设置或变化时调用
	UPROPERTY(BlueprintAssignable)
	// 定义变量 OnTeamChanged
	FTeamObservedAsyncDelegate OnTeamChanged;

// 访问修饰符 private
private:
	// 观察指定队伍 Actor 的队伍变化
	static UAsyncAction_ObserveTeam* InternalObserveTeamChanges(TScriptInterface<ILyraTeamAgentInterface> TeamActor);

// 访问修饰符 private
private:
	// 函数说明符：
	UFUNCTION()
	// OnWatchedAgentChangedTeam 函数声明
	void OnWatchedAgentChangedTeam(UObject* TeamAgent, int32 OldTeam, int32 NewTeam);

	// 定义变量 TeamInterfacePtr
	TWeakInterfacePtr<ILyraTeamAgentInterface> TeamInterfacePtr;
};
```

---

## 二、`AsyncAction_ObserveTeam.cpp`（50 行代码 / 99 行含注释）

```cpp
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
```
