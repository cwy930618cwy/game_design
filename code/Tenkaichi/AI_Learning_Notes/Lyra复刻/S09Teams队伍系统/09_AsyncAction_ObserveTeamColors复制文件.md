# 09 — `Teams\AsyncAction_ObserveTeamColors.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\AsyncAction_ObserveTeamColors.h`（**33 行**）+ `.cpp`（**77 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\AsyncAction_ObserveTeamColors.h` + `.cpp`
> **本文件已由 AI 直接写入 `Source\LyraGame\Teams\`**（用户 2026-12-17 授权），与磁盘内容一致。

---

## 一、`AsyncAction_ObserveTeamColors.h`（33 行代码 / 81 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入 可取消异步动作头
#include "Engine/CancellableAsyncAction.h"
// 引入 弱接口指针头
#include "UObject/WeakInterfacePtr.h"

// UHT 生成的反射代码；必须是最后一个 include
#include "AsyncAction_ObserveTeamColors.generated.h"

// 前置声明 class ILyraTeamAgentInterface
class ILyraTeamAgentInterface;
// 前置声明 class ULyraTeamDisplayAsset
class ULyraTeamDisplayAsset;
// 前置声明 struct FFrame
struct FFrame;

// 声明动态委托类型
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FTeamColorObservedAsyncDelegate, bool, bTeamSet, int32, TeamId, const ULyraTeamDisplayAsset*, DisplayAsset);

/**
 * 观察指定对象的队伍颜色变化
 */
UCLASS()
// 继承可取消异步动作 UCancellableAsyncAction
class UAsyncAction_ObserveTeamColors : public UCancellableAsyncAction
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
	// ObserveTeamColors 函数声明
	static UAsyncAction_ObserveTeamColors* ObserveTeamColors(UObject* TeamAgent);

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
	FTeamColorObservedAsyncDelegate OnTeamChanged;

// 访问修饰符 private
private:
	// BroadcastChange 函数声明
	void BroadcastChange(int32 NewTeam, const ULyraTeamDisplayAsset* DisplayAsset);

	// 函数说明符：
	UFUNCTION()
	// OnWatchedAgentChangedTeam 函数声明
	void OnWatchedAgentChangedTeam(UObject* TeamAgent, int32 OldTeam, int32 NewTeam);

	// 函数说明符：
	UFUNCTION()
	// OnDisplayAssetChanged 函数声明
	void OnDisplayAssetChanged(const ULyraTeamDisplayAsset* DisplayAsset);

	// 定义变量 TeamInterfacePtr
	TWeakInterfacePtr<ILyraTeamAgentInterface> TeamInterfacePtr;
	// 定义变量 TeamInterfaceObj
	TWeakObjectPtr<UObject> TeamInterfaceObj;

	// 定义变量 LastBroadcastTeamId
	int32 LastBroadcastTeamId = INDEX_NONE;
};
```

---

## 二、`AsyncAction_ObserveTeamColors.cpp`（77 行代码 / 150 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入 观察队伍颜色异步节点头
#include "Teams/AsyncAction_ObserveTeamColors.h"

// 引入 引擎头
#include "Engine/Engine.h"
// 引入 世界头
#include "Engine/World.h"
// 引入 队伍代理接口头（S06 第 22 轮已建）
#include "Teams/LyraTeamAgentInterface.h"
// 引入 队伍静态工具头
#include "Teams/LyraTeamStatics.h"
// 引入 队伍子系统头
#include "Teams/LyraTeamSubsystem.h"

// 内联 UHT 生成的反射代码
#include UE_INLINE_GENERATED_CPP_BY_NAME(AsyncAction_ObserveTeamColors)

// UAsyncAction_ObserveTeamColors::UAsyncAction_ObserveTeamColors 的定义
UAsyncAction_ObserveTeamColors::UAsyncAction_ObserveTeamColors(const FObjectInitializer& ObjectInitializer)
	// 初始化列表：Super(ObjectInitializer)
	: Super(ObjectInitializer)
{
}

// UAsyncAction_ObserveTeamColors::ObserveTeamColors 的定义
UAsyncAction_ObserveTeamColors* UAsyncAction_ObserveTeamColors::ObserveTeamColors(UObject* TeamAgent)
{
	// 定义变量 Action
	UAsyncAction_ObserveTeamColors* Action = nullptr;

	// 判断：TeamAgent != nullptr
	if (TeamAgent != nullptr)
	{
		// Action = 赋值
		Action = NewObject<UAsyncAction_ObserveTeamColors>();
		// Action->TeamInterfacePtr = 赋值
		Action->TeamInterfacePtr = TWeakInterfacePtr<ILyraTeamAgentInterface>(TeamAgent);
		// Action->TeamInterfaceObj = 赋值
		Action->TeamInterfaceObj = TeamAgent;
		// 调用 Action.RegisterWithGameInstance()
		Action->RegisterWithGameInstance(TeamAgent);
	}

	// 返回 Action;
	return Action;
}

// UAsyncAction_ObserveTeamColors::SetReadyToDestroy 的定义
void UAsyncAction_ObserveTeamColors::SetReadyToDestroy()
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

// UAsyncAction_ObserveTeamColors::Activate 的定义
void UAsyncAction_ObserveTeamColors::Activate()
{
	// 定义变量 bCouldSucceed
	bool bCouldSucceed = false;
	// 定义变量 CurrentTeamIndex
	int32 CurrentTeamIndex = INDEX_NONE;
	// 定义变量 CurrentDisplayAsset
	ULyraTeamDisplayAsset* CurrentDisplayAsset = nullptr;

	// 判断：ILyraTeamAgentInterface* TeamInterface = Tea
	if (ILyraTeamAgentInterface* TeamInterface = TeamInterfacePtr.Get())
	{
		// 判断：UWorld* World = GEngine->GetWorldFromContext
		if (UWorld* World = GEngine->GetWorldFromContextObject(TeamInterfaceObj.Get(), EGetWorldErrorMode::LogAndReturnNull))
		{
			// 取当前队伍信息
			CurrentTeamIndex = GenericTeamIdToInteger(TeamInterface->GetGenericTeamId());
			// CurrentDisplayAsset = 赋值
			CurrentDisplayAsset = ULyraTeamStatics::GetTeamDisplayAsset(World, CurrentTeamIndex);

			// 监听以后的队伍变化
			TeamInterface->GetTeamChangedDelegateChecked().AddDynamic(this, &ThisClass::OnWatchedAgentChangedTeam);

			// bCouldSucceed = 赋值
			bCouldSucceed = true;
		}
	}

	// 广播一次，让使用者拿到当前状态
	BroadcastChange(CurrentTeamIndex, CurrentDisplayAsset);

	// 没能绑上委托，以后也不会有更新
	if (!bCouldSucceed)
	{
		// SetReadyToDestroy 函数声明
		SetReadyToDestroy();
	}
}

// UAsyncAction_ObserveTeamColors::BroadcastChange 的定义
void UAsyncAction_ObserveTeamColors::BroadcastChange(int32 NewTeam, const ULyraTeamDisplayAsset* DisplayAsset)
{
	// 定义变量 World
	UWorld* World = GEngine->GetWorldFromContextObject(TeamInterfaceObj.Get(), EGetWorldErrorMode::LogAndReturnNull);
	// 定义变量 TeamSubsystem
	ULyraTeamSubsystem* TeamSubsystem = UWorld::GetSubsystem<ULyraTeamSubsystem>(World);

	// 定义变量 bTeamChanged
	const bool bTeamChanged = (LastBroadcastTeamId != NewTeam);

	// 停止监听旧队伍
	if ((TeamSubsystem != nullptr) && bTeamChanged && (LastBroadcastTeamId != INDEX_NONE))
	{
		// 调用 TeamSubsystem.GetTeamDisplayAssetChangedDelegate()
		TeamSubsystem->GetTeamDisplayAssetChangedDelegate(LastBroadcastTeamId).RemoveAll(this);
	}

	// 广播
	LastBroadcastTeamId = NewTeam;
	// 调用 OnTeamChanged.Broadcast()
	OnTeamChanged.Broadcast(NewTeam != INDEX_NONE, NewTeam, DisplayAsset);

	// 开始监听新队伍
	if ((TeamSubsystem != nullptr) && bTeamChanged && (NewTeam != INDEX_NONE))
	{
		// 调用 TeamSubsystem.GetTeamDisplayAssetChangedDelegate()
		TeamSubsystem->GetTeamDisplayAssetChangedDelegate(NewTeam).AddDynamic(this, &ThisClass::OnDisplayAssetChanged);
	}
}

// UAsyncAction_ObserveTeamColors::OnWatchedAgentChangedTeam 的定义
void UAsyncAction_ObserveTeamColors::OnWatchedAgentChangedTeam(UObject* TeamAgent, int32 OldTeam, int32 NewTeam)
{
	// 定义变量 DisplayAsset
	ULyraTeamDisplayAsset* DisplayAsset = ULyraTeamStatics::GetTeamDisplayAsset(TeamAgent, NewTeam);
	// BroadcastChange 函数声明
	BroadcastChange(NewTeam, DisplayAsset);
}

// UAsyncAction_ObserveTeamColors::OnDisplayAssetChanged 的定义
void UAsyncAction_ObserveTeamColors::OnDisplayAssetChanged(const ULyraTeamDisplayAsset* DisplayAsset)
{
	// BroadcastChange 函数声明
	BroadcastChange(LastBroadcastTeamId, DisplayAsset);
}
```
