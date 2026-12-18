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
