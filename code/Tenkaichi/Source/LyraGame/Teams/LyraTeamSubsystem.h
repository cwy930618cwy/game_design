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
