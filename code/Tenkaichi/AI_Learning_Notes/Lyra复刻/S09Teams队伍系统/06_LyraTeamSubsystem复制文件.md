# 06 — `Teams\LyraTeamSubsystem.h` + `.cpp` 复制文件

> 依据：`E:\ue5\LyraStarterGame\Source\LyraGame\Teams\LyraTeamSubsystem.h`（**80 行**）+ `.cpp`（**325 行**）
> 你新建文件：`E:\ue5\game_design\code\Tenkaichi\Source\LyraGame\Teams\LyraTeamSubsystem.h` + `.cpp`
> **本文件已由 AI 直接写入 `Source\LyraGame\Teams\`**（用户 2026-12-17 授权），与磁盘内容一致。

---

## 一、`LyraTeamSubsystem.h`（80 行代码 / 197 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 只编译一次
#pragma once

// 引入 世界子系统头
#include "Subsystems/WorldSubsystem.h"

// UHT 生成的反射代码；必须是最后一个 include
#include "LyraTeamSubsystem.generated.h"

// 前置声明 class AActor
class AActor;
// 前置声明 class ALyraPlayerState
class ALyraPlayerState;
// 前置声明 class ALyraTeamInfoBase
class ALyraTeamInfoBase;
// 前置声明 class ALyraTeamPrivateInfo
class ALyraTeamPrivateInfo;
// 前置声明 class ALyraTeamPublicInfo
class ALyraTeamPublicInfo;
// 前置声明 class FSubsystemCollectionBase
class FSubsystemCollectionBase;
// 前置声明 class ULyraTeamDisplayAsset
class ULyraTeamDisplayAsset;
// 前置声明 struct FFrame
struct FFrame;
// 前置声明 struct FGameplayTag
struct FGameplayTag;

// 声明动态委托类型
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLyraTeamDisplayAssetChangedDelegate, const ULyraTeamDisplayAsset*, DisplayAsset);

// 声明为 USTRUCT：
USTRUCT()
// 每支队伍的跟踪信息结构体（USTRUCT）
struct FLyraTeamTrackingInfo
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	// 属性说明符：
	UPROPERTY()
	// 定义变量 PublicInfo
	TObjectPtr<ALyraTeamPublicInfo> PublicInfo = nullptr;

	// 属性说明符：
	UPROPERTY()
	// 定义变量 PrivateInfo
	TObjectPtr<ALyraTeamPrivateInfo> PrivateInfo = nullptr;

	// 属性说明符：
	UPROPERTY()
	// 定义变量 DisplayAsset
	TObjectPtr<ULyraTeamDisplayAsset> DisplayAsset = nullptr;

	// 属性说明符：
	UPROPERTY()
	// 定义变量 OnTeamDisplayAssetChanged
	FOnLyraTeamDisplayAssetChangedDelegate OnTeamDisplayAssetChanged;

// 访问修饰符 public
public:
	// SetTeamInfo 函数声明
	void SetTeamInfo(ALyraTeamInfoBase* Info);
	// RemoveTeamInfo 函数声明
	void RemoveTeamInfo(ALyraTeamInfoBase* Info);
};

// 比较两个 Actor 队伍归属的结果
UENUM(BlueprintType)
// 比较两个 Actor 队伍归属的结果枚举（UENUM）
enum class ELyraTeamComparison : uint8
{
	// 两个 Actor 属于同一队
	OnSameTeam,

	// 两个 Actor 属于不同队
	DifferentTeams,

	// 其中一个（或两个）无效 / 不属于任何队伍
	InvalidArgument
};

/** 便于访问队伍信息的子系统（给 Pawn / PlayerState 这类队伍相关 Actor 用） */
UCLASS()
// 继承世界子系统 UWorldSubsystem（每个世界一个实例）
class LYRAGAME_API ULyraTeamSubsystem : public UWorldSubsystem
{
	// UHT 生成的样板代码
	GENERATED_BODY()

// 访问修饰符 public
public:
	// ULyraTeamSubsystem 函数声明
	ULyraTeamSubsystem();

	// ~USubsystem 接口
	// Initialize 函数声明
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	// Deinitialize 函数声明
	virtual void Deinitialize() override;
	// ~USubsystem 接口结束

	// 尝试注册一支新队伍
	bool RegisterTeamInfo(ALyraTeamInfoBase* TeamInfo);

	// 尝试注销一支队伍，没成功返回 false
	bool UnregisterTeamInfo(ALyraTeamInfoBase* TeamInfo);

	// 如果可能，改变这个 Actor 所属的队伍
	// 注意：这个函数只能在服务器权威端调用
	bool ChangeTeamForActor(AActor* ActorToChange, int32 NewTeamId);

	// 返回对象所属队伍；不属于任何队伍时返回 INDEX_NONE
	int32 FindTeamFromObject(const UObject* TestObject) const;

	// 返回这个 Actor 关联的玩家状态；没关联玩家时返回 nullptr
	const ALyraPlayerState* FindPlayerStateFromActor(const AActor* PossibleTeamActor) const;

	// 返回对象所属队伍；不属于任何队伍时返回 INDEX_NONE
	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category=Teams, meta=(Keywords="Get"))
	// FindTeamFromActor 函数声明
	void FindTeamFromActor(const UObject* TestActor, bool& bIsPartOfTeam, int32& TeamId) const;

	// 比较两个 Actor 的队伍，返回同队 / 不同队 / 无效
	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category=Teams, meta=(ExpandEnumAsExecs=ReturnValue))
	// CompareTeams 函数声明
	ELyraTeamComparison CompareTeams(const UObject* A, const UObject* B, int32& TeamIdA, int32& TeamIdB) const;

	// 比较两个 Actor 的队伍，返回同队 / 不同队 / 无效
	ELyraTeamComparison CompareTeams(const UObject* A, const UObject* B) const;

	// 结合友伤设置，返回发起者能否伤害目标
	bool CanCauseDamage(const UObject* Instigator, const UObject* Target, bool bAllowDamageToSelf = true) const;

	// 给标签加若干层（StackCount 小于 1 时不做事）
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Teams)
	// AddTeamTagStack 函数声明
	void AddTeamTagStack(int32 TeamId, FGameplayTag Tag, int32 StackCount);

	// 从标签减若干层（StackCount 小于 1 时不做事）
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Teams)
	// RemoveTeamTagStack 函数声明
	void RemoveTeamTagStack(int32 TeamId, FGameplayTag Tag, int32 StackCount);

	// 返回指定标签的层数（没有这个标签时返回 0）
	UFUNCTION(BlueprintCallable, Category=Teams)
	// GetTeamTagStackCount 函数声明
	int32 GetTeamTagStackCount(int32 TeamId, FGameplayTag Tag) const;

	// 指定标签至少有 1 层时返回 true
	UFUNCTION(BlueprintCallable, Category=Teams)
	// TeamHasTag 函数声明
	bool TeamHasTag(int32 TeamId, FGameplayTag Tag) const;

	// 指定队伍存在时返回 true
	UFUNCTION(BlueprintCallable, Category=Teams)
	// DoesTeamExist 函数声明
	bool DoesTeamExist(int32 TeamId) const;

	// 按「观察者队伍」的视角取指定队伍的显示资产
	// （「本地玩家永远蓝队」这类玩法需要传观察者）
	UFUNCTION(BlueprintCallable, Category=Teams)
	// GetTeamDisplayAsset 函数声明
	ULyraTeamDisplayAsset* GetTeamDisplayAsset(int32 TeamId, int32 ViewerTeamId);

	// 按「观察者队伍」的视角取指定队伍的显示资产
	// （「本地玩家永远蓝队」这类玩法需要传观察者）
	UFUNCTION(BlueprintCallable, Category = Teams)
	// GetEffectiveTeamDisplayAsset 函数声明
	ULyraTeamDisplayAsset* GetEffectiveTeamDisplayAsset(int32 TeamId, UObject* ViewerTeamAgent);

	// 取所有队伍的列表
	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category=Teams)
	// GetTeamIDs 函数声明
	TArray<int32> GetTeamIDs() const;

	// 显示资产被编辑时调用，让所有队伍颜色观察者刷新
	void NotifyTeamDisplayAssetModified(ULyraTeamDisplayAsset* ModifiedAsset);

	// 登记「指定队伍 ID 的显示资产变化通知」
	FOnLyraTeamDisplayAssetChangedDelegate& GetTeamDisplayAssetChangedDelegate(int32 TeamId);

// 访问修饰符 private
private:
	// 属性说明符：
	UPROPERTY()
	// 定义变量 TeamMap
	TMap<int32, FLyraTeamTrackingInfo> TeamMap;

	// 定义变量 CheatManagerRegistrationHandle
	FDelegateHandle CheatManagerRegistrationHandle;
};
```

---

## 二、`LyraTeamSubsystem.cpp`（325 行代码 / 572 行含注释）

```cpp
// 版权声明：Epic Games 保留所有权利

// 引入 队伍子系统头
#include "Teams/LyraTeamSubsystem.h"

// 引入 GAS 全局头
#include "AbilitySystemGlobals.h"
// 引入 控制器头
#include "GameFramework/Controller.h"
// 引入 Pawn 头
#include "GameFramework/Pawn.h"
// 引入 日志频道头
#include "LyraLogChannels.h"
// 引入 队伍代理接口头
#include "LyraTeamAgentInterface.h"
// 引入 队伍作弊类头
#include "LyraTeamCheats.h"
// 引入 队伍私有信息头
#include "LyraTeamPrivateInfo.h"
// 引入 队伍公开信息头
#include "LyraTeamPublicInfo.h"
// 引入 玩家状态头（S12 才建）
#include "Player/LyraPlayerState.h"
// 引入 队伍信息基类头
#include "Teams/LyraTeamInfoBase.h"

// 内联 UHT 生成的反射代码
#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraTeamSubsystem)

// 前置声明 class FSubsystemCollectionBase
class FSubsystemCollectionBase;

// 分隔线（70 个斜杠）
// FLyraTeamTrackingInfo（每支队伍的跟踪信息）

// FLyraTeamTrackingInfo::SetTeamInfo 的定义
void FLyraTeamTrackingInfo::SetTeamInfo(ALyraTeamInfoBase* Info)
{
	// 判断：ALyraTeamPublicInfo* NewPublicInfo = Cast<AL
	if (ALyraTeamPublicInfo* NewPublicInfo = Cast<ALyraTeamPublicInfo>(Info))
	{
		// 确保条件成立（失败打日志）
		ensure((PublicInfo == nullptr) || (PublicInfo == NewPublicInfo));
		// PublicInfo = 赋值
		PublicInfo = NewPublicInfo;

		// 定义变量 OldDisplayAsset
		ULyraTeamDisplayAsset* OldDisplayAsset = DisplayAsset;
		// DisplayAsset = 赋值
		DisplayAsset = NewPublicInfo->GetTeamDisplayAsset();

		// 判断：OldDisplayAsset != DisplayAsset
		if (OldDisplayAsset != DisplayAsset)
		{
			// 调用 OnTeamDisplayAssetChanged.Broadcast()
			OnTeamDisplayAssetChanged.Broadcast(DisplayAsset);
		}
	}
	// 否则分支
	else if (ALyraTeamPrivateInfo* NewPrivateInfo = Cast<ALyraTeamPrivateInfo>(Info))
	{
		// 确保条件成立（失败打日志）
		ensure((PrivateInfo == nullptr) || (PrivateInfo == NewPrivateInfo));
		// PrivateInfo = 赋值
		PrivateInfo = NewPrivateInfo;
	}
	// 否则分支
	else
	{
		// 断言（带格式化消息）
		checkf(false, TEXT("Expected a public or private team info but got %s"), *GetPathNameSafe(Info))
	}
}

// FLyraTeamTrackingInfo::RemoveTeamInfo 的定义
void FLyraTeamTrackingInfo::RemoveTeamInfo(ALyraTeamInfoBase* Info)
{
	// 判断：PublicInfo == Info
	if (PublicInfo == Info)
	{
		// PublicInfo = 赋值
		PublicInfo = nullptr;
	}
	// 否则分支
	else if (PrivateInfo == Info)
	{
		// PrivateInfo = 赋值
		PrivateInfo = nullptr;
	}
	// 否则分支
	else
	{
		// 确保条件成立（失败打日志）
		ensureMsgf(false, TEXT("Expected a previously registered team info but got %s"), *GetPathNameSafe(Info));
	}
}

// 分隔线（70 个斜杠）
// ULyraTeamSubsystem（队伍子系统）

// ULyraTeamSubsystem::ULyraTeamSubsystem 的定义
ULyraTeamSubsystem::ULyraTeamSubsystem()
{
}

// ULyraTeamSubsystem::Initialize 的定义
void ULyraTeamSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	// Super::Initialize 的定义
	Super::Initialize(Collection);
	
	// 定义 lambda：AddTeamCheats
	auto AddTeamCheats = [](UCheatManager* CheatManager)
	{
		// 调用 CheatManager.AddCheatManagerExtension()
		CheatManager->AddCheatManagerExtension(NewObject<ULyraTeamCheats>(CheatManager));
	};

	// CheatManagerRegistrationHandle = 赋值
	CheatManagerRegistrationHandle = UCheatManager::RegisterForOnCheatManagerCreated(FOnCheatManagerCreated::FDelegate::CreateLambda(AddTeamCheats));
}

// ULyraTeamSubsystem::Deinitialize 的定义
void ULyraTeamSubsystem::Deinitialize()
{
	// UCheatManager::UnregisterFromOnCheatManagerCreated 的定义
	UCheatManager::UnregisterFromOnCheatManagerCreated(CheatManagerRegistrationHandle);

	// Super::Deinitialize 的定义
	Super::Deinitialize();
}

// ULyraTeamSubsystem::RegisterTeamInfo 的定义
bool ULyraTeamSubsystem::RegisterTeamInfo(ALyraTeamInfoBase* TeamInfo)
{
	// 判断：!ensure(TeamInfo
	if (!ensure(TeamInfo))
	{
		// 返回 false;
		return false;
	}

	// 定义变量 TeamId
	const int32 TeamId = TeamInfo->GetTeamId();
	// 判断：ensure(TeamId != INDEX_NONE
	if (ensure(TeamId != INDEX_NONE))
	{
		// 定义变量 Entry
		FLyraTeamTrackingInfo& Entry = TeamMap.FindOrAdd(TeamId);
		// 调用 Entry.SetTeamInfo()
		Entry.SetTeamInfo(TeamInfo);

		// 返回 true;
		return true;
	}

	// 返回 false;
	return false;
}

// ULyraTeamSubsystem::UnregisterTeamInfo 的定义
bool ULyraTeamSubsystem::UnregisterTeamInfo(ALyraTeamInfoBase* TeamInfo)
{
	// 判断：!ensure(TeamInfo
	if (!ensure(TeamInfo))
	{
		// 返回 false;
		return false;
	}

	// 定义变量 TeamId
	const int32 TeamId = TeamInfo->GetTeamId();
	// 判断：ensure(TeamId != INDEX_NONE
	if (ensure(TeamId != INDEX_NONE))
	{
		// 定义变量 Entry
		FLyraTeamTrackingInfo* Entry = TeamMap.Find(TeamId);

		// 找不到条目：可能是上个世界留下的残留 Actor，忽略它
		if (Entry)
		{
			// 调用 Entry.RemoveTeamInfo()
			Entry->RemoveTeamInfo(TeamInfo);

			// 返回 true;
			return true;
		}
	}

	// 返回 false;
	return false;
}

// ULyraTeamSubsystem::ChangeTeamForActor 的定义
bool ULyraTeamSubsystem::ChangeTeamForActor(AActor* ActorToChange, int32 NewTeamIndex)
{
	// 定义变量 NewTeamID
	const FGenericTeamId NewTeamID = IntegerToGenericTeamId(NewTeamIndex);
	// 判断：ALyraPlayerState* LyraPS = const_cast<ALyraP
	if (ALyraPlayerState* LyraPS = const_cast<ALyraPlayerState*>(FindPlayerStateFromActor(ActorToChange)))
	{
		// 调用 LyraPS.SetGenericTeamId()
		LyraPS->SetGenericTeamId(NewTeamID);
		// 返回 true;
		return true;
	}
	// 否则分支
	else if (ILyraTeamAgentInterface* TeamActor = Cast<ILyraTeamAgentInterface>(ActorToChange))
	{
		// 调用 TeamActor.SetGenericTeamId()
		TeamActor->SetGenericTeamId(NewTeamID);
		// 返回 true;
		return true;
	}
	// 否则分支
	else
	{
		// 返回 false;
		return false;
	}
}

// ULyraTeamSubsystem::FindTeamFromObject 的定义
int32 ULyraTeamSubsystem::FindTeamFromObject(const UObject* TestObject) const
{
	// 看它本身是不是队伍代理
	if (const ILyraTeamAgentInterface* ObjectWithTeamInterface = Cast<ILyraTeamAgentInterface>(TestObject))
	{
		// 返回 GenericTeamIdToInteger(ObjectWithTeamInterfa
		return GenericTeamIdToInteger(ObjectWithTeamInterface->GetGenericTeamId());
	}

	// 判断：const AActor* TestActor = Cast<const AActor>
	if (const AActor* TestActor = Cast<const AActor>(TestObject))
	{
		// 看它的发起者是不是队伍 Actor
		if (const ILyraTeamAgentInterface* InstigatorWithTeamInterface = Cast<ILyraTeamAgentInterface>(TestActor->GetInstigator()))
		{
			// 返回 GenericTeamIdToInteger(InstigatorWithTeamInt
			return GenericTeamIdToInteger(InstigatorWithTeamInterface->GetGenericTeamId());
		}

		// TeamInfo 类 Actor 没有队伍接口，需要特殊处理
		if (const ALyraTeamInfoBase* TeamInfo = Cast<ALyraTeamInfoBase>(TestActor))
		{
			// 返回 TeamInfo->GetTeamId();
			return TeamInfo->GetTeamId();
		}

		// 退回到找它关联的玩家状态
		if (const ALyraPlayerState* LyraPS = FindPlayerStateFromActor(TestActor))
		{
			// 返回 LyraPS->GetTeamId();
			return LyraPS->GetTeamId();
		}
	}

	// 返回 INDEX_NONE;
	return INDEX_NONE;
}

// ULyraTeamSubsystem::FindPlayerStateFromActor 的定义
const ALyraPlayerState* ULyraTeamSubsystem::FindPlayerStateFromActor(const AActor* PossibleTeamActor) const
{
	// 判断：PossibleTeamActor != nullptr
	if (PossibleTeamActor != nullptr)
	{
		// 判断：const APawn* Pawn = Cast<const APawn>(Possib
		if (const APawn* Pawn = Cast<const APawn>(PossibleTeamActor))
		{
			// @TODO: 考虑改用接口，或让队伍 Actor 向子系统注册、由子系统维护一张表？（或 LWC 风格）
			if (ALyraPlayerState* LyraPS = Pawn->GetPlayerState<ALyraPlayerState>())
			{
				// 返回 LyraPS;
				return LyraPS;
			}
		}
		// 否则分支
		else if (const AController* PC = Cast<const AController>(PossibleTeamActor))
		{
			// 判断：ALyraPlayerState* LyraPS = Cast<ALyraPlayerS
			if (ALyraPlayerState* LyraPS = Cast<ALyraPlayerState>(PC->PlayerState))
			{
				// 返回 LyraPS;
				return LyraPS;
			}
		}
		// 否则分支
		else if (const ALyraPlayerState* LyraPS = Cast<const ALyraPlayerState>(PossibleTeamActor))
		{
			// 返回 LyraPS;
			return LyraPS; 
		}

		// 试试发起者
// 如果（取得发起者）—— 被注释掉的旧代码
// 		{
// 如果（断言发起者不是自己）—— 被注释掉的旧代码
// 			{
// 返回发起者的玩家状态 —— 被注释掉的旧代码
// 			}
// 		}
	}

	// 返回 nullptr;
	return nullptr;
}

// ULyraTeamSubsystem::CompareTeams 的定义
ELyraTeamComparison ULyraTeamSubsystem::CompareTeams(const UObject* A, const UObject* B, int32& TeamIdA, int32& TeamIdB) const
{
	// TeamIdA = 赋值
	TeamIdA = FindTeamFromObject(Cast<const AActor>(A));
	// TeamIdB = 赋值
	TeamIdB = FindTeamFromObject(Cast<const AActor>(B));

	// 判断：(TeamIdA == INDEX_NONE) || (TeamIdB == INDEX
	if ((TeamIdA == INDEX_NONE) || (TeamIdB == INDEX_NONE))
	{
		// 返回 ELyraTeamComparison::InvalidArgument;
		return ELyraTeamComparison::InvalidArgument;
	}
	// 否则分支
	else
	{
		// 返回 (TeamIdA == TeamIdB) ? ELyraTeamComparison::
		return (TeamIdA == TeamIdB) ? ELyraTeamComparison::OnSameTeam : ELyraTeamComparison::DifferentTeams;
	}
}

// ULyraTeamSubsystem::CompareTeams 的定义
ELyraTeamComparison ULyraTeamSubsystem::CompareTeams(const UObject* A, const UObject* B) const
{
	// 定义变量 TeamIdA
	int32 TeamIdA;
	// 定义变量 TeamIdB
	int32 TeamIdB;
	// 返回 CompareTeams(A, B, /*out*/ TeamIdA, /*out*/ 
	return CompareTeams(A, B, /*out*/ TeamIdA, /*out*/ TeamIdB);
}

// ULyraTeamSubsystem::FindTeamFromActor 的定义
void ULyraTeamSubsystem::FindTeamFromActor(const UObject* TestObject, bool& bIsPartOfTeam, int32& TeamId) const
{
	// TeamId = 赋值
	TeamId = FindTeamFromObject(TestObject);
	// bIsPartOfTeam = 赋值
	bIsPartOfTeam = TeamId != INDEX_NONE;
}

// ULyraTeamSubsystem::AddTeamTagStack 的定义
void ULyraTeamSubsystem::AddTeamTagStack(int32 TeamId, FGameplayTag Tag, int32 StackCount)
{
	// 定义 lambda：FailureHandler
	auto FailureHandler = [&](const FString& ErrorMessage)
	{
		// 输出日志
		UE_LOG(LogLyraTeams, Error, TEXT("AddTeamTagStack(TeamId: %d, Tag: %s, StackCount: %d) %s"), TeamId, *Tag.ToString(), StackCount, *ErrorMessage);
	};

	// 判断：FLyraTeamTrackingInfo* Entry = TeamMap.Find(
	if (FLyraTeamTrackingInfo* Entry = TeamMap.Find(TeamId))
	{
		// 判断：Entry->PublicInfo
		if (Entry->PublicInfo)
		{
			// 判断：Entry->PublicInfo->HasAuthority(
			if (Entry->PublicInfo->HasAuthority())
			{
				// 调用 TeamTags.AddStack()
				Entry->PublicInfo->TeamTags.AddStack(Tag, StackCount);
			}
			// 否则分支
			else
			{
				// FailureHandler 函数声明
				FailureHandler(TEXT("failed because it was called on a client"));
			}
		}
		// 否则分支
		else
		{
			// FailureHandler 函数声明
			FailureHandler(TEXT("failed because there is no team info spawned yet (called too early, before the experience was ready)"));
		}
	}
	// 否则分支
	else
	{
		// FailureHandler 函数声明
		FailureHandler(TEXT("failed because it was passed an unknown team id"));
	}
}

// ULyraTeamSubsystem::RemoveTeamTagStack 的定义
void ULyraTeamSubsystem::RemoveTeamTagStack(int32 TeamId, FGameplayTag Tag, int32 StackCount)
{
	// 定义 lambda：FailureHandler
	auto FailureHandler = [&](const FString& ErrorMessage)
	{
		// 输出日志
		UE_LOG(LogLyraTeams, Error, TEXT("RemoveTeamTagStack(TeamId: %d, Tag: %s, StackCount: %d) %s"), TeamId, *Tag.ToString(), StackCount, *ErrorMessage);
	};

	// 判断：FLyraTeamTrackingInfo* Entry = TeamMap.Find(
	if (FLyraTeamTrackingInfo* Entry = TeamMap.Find(TeamId))
	{
		// 判断：Entry->PublicInfo
		if (Entry->PublicInfo)
		{
			// 判断：Entry->PublicInfo->HasAuthority(
			if (Entry->PublicInfo->HasAuthority())
			{
				// 调用 TeamTags.RemoveStack()
				Entry->PublicInfo->TeamTags.RemoveStack(Tag, StackCount);
			}
			// 否则分支
			else
			{
				// FailureHandler 函数声明
				FailureHandler(TEXT("failed because it was called on a client"));
			}
		}
		// 否则分支
		else
		{
			// FailureHandler 函数声明
			FailureHandler(TEXT("failed because there is no team info spawned yet (called too early, before the experience was ready)"));
		}
	}
	// 否则分支
	else
	{
		// FailureHandler 函数声明
		FailureHandler(TEXT("failed because it was passed an unknown team id"));
	}
}

// ULyraTeamSubsystem::GetTeamTagStackCount 的定义
int32 ULyraTeamSubsystem::GetTeamTagStackCount(int32 TeamId, FGameplayTag Tag) const
{
	// 判断：const FLyraTeamTrackingInfo* Entry = TeamMap
	if (const FLyraTeamTrackingInfo* Entry = TeamMap.Find(TeamId))
	{
		// 定义变量 PublicStackCount
		const int32 PublicStackCount = (Entry->PublicInfo != nullptr) ? Entry->PublicInfo->TeamTags.GetStackCount(Tag) : 0;
		// 定义变量 PrivateStackCount
		const int32 PrivateStackCount = (Entry->PrivateInfo != nullptr) ? Entry->PrivateInfo->TeamTags.GetStackCount(Tag) : 0;
		// 返回 PublicStackCount + PrivateStackCount;
		return PublicStackCount + PrivateStackCount;
	}
	// 否则分支
	else
	{
		// 输出日志
		UE_LOG(LogLyraTeams, Verbose, TEXT("GetTeamTagStackCount(TeamId: %d, Tag: %s) failed because it was passed an unknown team id"), TeamId, *Tag.ToString());
		// 返回 0;
		return 0;
	}
}

// ULyraTeamSubsystem::TeamHasTag 的定义
bool ULyraTeamSubsystem::TeamHasTag(int32 TeamId, FGameplayTag Tag) const
{
	// 返回 GetTeamTagStackCount(TeamId, Tag) > 0;
	return GetTeamTagStackCount(TeamId, Tag) > 0;
}

// ULyraTeamSubsystem::DoesTeamExist 的定义
bool ULyraTeamSubsystem::DoesTeamExist(int32 TeamId) const
{
	// 返回 TeamMap.Contains(TeamId);
	return TeamMap.Contains(TeamId);
}

// ULyraTeamSubsystem::GetTeamIDs 的定义
TArray<int32> ULyraTeamSubsystem::GetTeamIDs() const
{
	// 定义变量 Result
	TArray<int32> Result;
	// 调用 TeamMap.GenerateKeyArray()
	TeamMap.GenerateKeyArray(Result);
	// 调用 Result.Sort()
	Result.Sort();
	// 返回 Result;
	return Result;
}

// ULyraTeamSubsystem::CanCauseDamage 的定义
bool ULyraTeamSubsystem::CanCauseDamage(const UObject* Instigator, const UObject* Target, bool bAllowDamageToSelf) const
{
	// 判断：bAllowDamageToSelf
	if (bAllowDamageToSelf)
	{
		// 判断：(Instigator == Target) || (FindPlayerStateFr
		if ((Instigator == Target) || (FindPlayerStateFromActor(Cast<AActor>(Instigator)) == FindPlayerStateFromActor(Cast<AActor>(Target))))
		{
			// 返回 true;
			return true;
		}
	}

	// 定义变量 InstigatorTeamId
	int32 InstigatorTeamId;
	// 定义变量 TargetTeamId
	int32 TargetTeamId;
	// 定义变量 Relationship
	const ELyraTeamComparison Relationship = CompareTeams(Instigator, Target, /*out*/ InstigatorTeamId, /*out*/ TargetTeamId);
	// 判断：Relationship == ELyraTeamComparison::Differe
	if (Relationship == ELyraTeamComparison::DifferentTeams)
	{
		// 返回 true;
		return true;
	}
	// 否则分支
	else if ((Relationship == ELyraTeamComparison::InvalidArgument) && (InstigatorTeamId != INDEX_NONE))
	{
		// 暂时允许伤害无队伍 Actor（只要有能力系统组件）
		// @TODO: 这是临时方案，等练习假人有队伍归属后再改
		return UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Cast<const AActor>(Target)) != nullptr;
	}

	// 返回 false;
	return false;
}

// ULyraTeamSubsystem::GetTeamDisplayAsset 的定义
ULyraTeamDisplayAsset* ULyraTeamSubsystem::GetTeamDisplayAsset(int32 TeamId, int32 ViewerTeamId)
{
	// 目前忽略 ViewerTeamId

	// 判断：FLyraTeamTrackingInfo* Entry = TeamMap.Find(
	if (FLyraTeamTrackingInfo* Entry = TeamMap.Find(TeamId))
	{
		// 返回 Entry->DisplayAsset;
		return Entry->DisplayAsset;
	}

	// 返回 nullptr;
	return nullptr;
}

// ULyraTeamSubsystem::GetEffectiveTeamDisplayAsset 的定义
ULyraTeamDisplayAsset* ULyraTeamSubsystem::GetEffectiveTeamDisplayAsset(int32 TeamId, UObject* ViewerTeamAgent)
{
	// 返回 GetTeamDisplayAsset(TeamId, FindTeamFromObje
	return GetTeamDisplayAsset(TeamId, FindTeamFromObject(ViewerTeamAgent));
}

// ULyraTeamSubsystem::NotifyTeamDisplayAssetModified 的定义
void ULyraTeamSubsystem::NotifyTeamDisplayAssetModified(ULyraTeamDisplayAsset* /*ModifiedAsset*/)
{
	// 显示资产被编辑时目前广播给所有观察者，而不是只广播被编辑的那个
	for (const auto& KVP : TeamMap)
	{
		// 定义变量 TeamId
		const int32 TeamId = KVP.Key;
		// 定义变量 TrackingInfo
		const FLyraTeamTrackingInfo& TrackingInfo = KVP.Value;

		// 调用 OnTeamDisplayAssetChanged.Broadcast()
		TrackingInfo.OnTeamDisplayAssetChanged.Broadcast(TrackingInfo.DisplayAsset);
	}
}

// ULyraTeamSubsystem::GetTeamDisplayAssetChangedDelegate 的定义
FOnLyraTeamDisplayAssetChangedDelegate& ULyraTeamSubsystem::GetTeamDisplayAssetChangedDelegate(int32 TeamId)
{
	// 返回 TeamMap.FindOrAdd(TeamId).OnTeamDisplayAsset
	return TeamMap.FindOrAdd(TeamId).OnTeamDisplayAssetChanged;
}
```
