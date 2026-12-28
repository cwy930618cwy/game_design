// Copyright Epic Games, Inc. All Rights Reserved.
// 版权归 Epic Games 所有，保留所有权利。
#include "LyraPawnExtensionComponent.h"
#include "Components/GameFrameworkComponentManager.h"
#include "Components/GameFrameworkComponentDelegates.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "LyraGameplayTags.h"
#include "Net/UnrealNetwork.h"

// 全部角色共用功能名，具体状态由管理器按角色分别保存。
const FName ULyraPawnExtensionComponent::NAME_ActorFeatureName("PawnExtension");

// 将初始化器交给父类，之后只在事件到达时工作。
ULyraPawnExtensionComponent::ULyraPawnExtensionComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

// 组件注册时登记功能，使其他组件能够等待它。
void ULyraPawnExtensionComponent::OnRegister()
{
	Super::OnRegister();
	RegisterInitStateFeature();
}

// 监听全部参与者，进入已生成状态并尝试继续。
void ULyraPawnExtensionComponent::BeginPlay()
{
	Super::BeginPlay();
	BindOnActorInitStateChanged(NAME_None, FGameplayTag(), false);
	ensure(TryToChangeInitState(LyraGameplayTags::InitState_Spawned));
	CheckDefaultInitialization();
}

// 先注销功能，再让父类处理引擎传来的离场原因。
void ULyraPawnExtensionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnregisterInitStateFeature();
	Super::EndPlay(EndPlayReason);
}

// 任一其他组件取得数据时，都可能满足继续初始化的条件。
void ULyraPawnExtensionComponent::OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
	if (Params.FeatureName != NAME_ActorFeatureName && Params.FeatureState == LyraGameplayTags::InitState_DataAvailable)
	{
		CheckDefaultInitialization();
	}
}

// 由引擎依次验证状态转换，等待中的组件会在下一次通知时继续。
void ULyraPawnExtensionComponent::CheckDefaultInitialization()
{
	CheckDefaultInitializationForImplementers();
	// 状态顺序与游戏实例中的注册顺序一致。
	static const TArray<FGameplayTag> StateChain = {
		LyraGameplayTags::InitState_Spawned, LyraGameplayTags::InitState_DataAvailable,
		LyraGameplayTags::InitState_DataInitialized, LyraGameplayTags::InitState_GameplayReady
	};
	ContinueInitStateChain(StateChain);
}

// 每次只检查相邻的两个状态，返回真时由管理器执行这次转换。
bool ULyraPawnExtensionComponent::CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const
{
	// 从当前组件的拥有者取得 Pawn。
	APawn* Pawn = GetPawn<APawn>();
	if (!CurrentState.IsValid() && DesiredState == LyraGameplayTags::InitState_Spawned)
	{
		return Pawn != nullptr;
	}
	if (CurrentState == LyraGameplayTags::InitState_Spawned && DesiredState == LyraGameplayTags::InitState_DataAvailable)
	{
		return PawnData && ((!Pawn->HasAuthority() && !Pawn->IsLocallyControlled()) || Pawn->GetController());
	}
	if (CurrentState == LyraGameplayTags::InitState_DataAvailable && DesiredState == LyraGameplayTags::InitState_DataInitialized)
	{
		return Manager->HaveAllFeaturesReachedInitState(Pawn, LyraGameplayTags::InitState_DataAvailable);
	}
	return CurrentState == LyraGameplayTags::InitState_DataInitialized && DesiredState == LyraGameplayTags::InitState_GameplayReady;
}

// 让客户端也能收到服务端指定的角色数据，OutLifetimeProps 由引擎收集。
void ULyraPawnExtensionComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ULyraPawnExtensionComponent, PawnData);
}

// 同一角色只需查询现有组件，无需额外创建。
ULyraPawnExtensionComponent* ULyraPawnExtensionComponent::FindPawnExtensionComponent(const AActor* Actor)
{
	return Actor ? Actor->FindComponentByClass<ULyraPawnExtensionComponent>() : nullptr;
}

// 生成端在数据尚未指定时写入配置，并请求同步。
void ULyraPawnExtensionComponent::SetPawnData(const ULyraPawnData* InPawnData)
{
	if (InPawnData && !PawnData && GetOwner()->HasAuthority())
	{
		PawnData = InPawnData;
		GetOwner()->ForceNetUpdate();
		CheckDefaultInitialization();
	}
}

// 收到服务端配置，重新检查准备条件。
void ULyraPawnExtensionComponent::OnRep_PawnData()
{
	CheckDefaultInitialization();
}

// 控制器可能晚于角色创建。
void ULyraPawnExtensionComponent::HandleControllerChanged()
{
	CheckDefaultInitialization();
}

// 玩家状态可能晚于角色到达客户端。
void ULyraPawnExtensionComponent::HandlePlayerStateReplicated()
{
	CheckDefaultInitialization();
}

// 本地玩家的输入组件已创建，英雄组件可以继续准备。
void ULyraPawnExtensionComponent::SetupPlayerInputComponent()
{
	CheckDefaultInitialization();
}
