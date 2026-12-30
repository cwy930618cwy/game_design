// 版权归 Epic Games 所有，保留所有权利。
#include "LyraExperienceManagerComponent.h"
#include "Engine/StreamableManager.h"
#include "Engine/World.h"
#include "GameFeaturesSubsystemSettings.h"
#include "LyraExperienceDefinition.h"
#include "Net/UnrealNetwork.h"
#include "System/LyraAssetManager.h"

// 允许组件随所属的 GameState 复制。
ULyraExperienceManagerComponent::ULyraExperienceManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetIsReplicatedByDefault(true);
}

// 由 UE 传入可写的复制清单 OutLifetimeProps，把当前体验加入清单。无返回值。
void ULyraExperienceManagerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, CurrentExperience);
}

// 把游戏模式选中的标识解析为体验蓝图类，读取它的类默认对象。
void ULyraExperienceManagerComponent::SetCurrentExperience(FPrimaryAssetId ExperienceId)
{
	// 资产扫描表将主资产标识对应到生成类的路径。
	const FSoftObjectPath AssetPath = ULyraAssetManager::Get().GetPrimaryAssetPath(ExperienceId);
	// 先取体验定义本身，再按需加载它关联的资源包。
	const TSubclassOf<ULyraExperienceDefinition> AssetClass = Cast<UClass>(AssetPath.TryLoad());
	if (!ensure(AssetClass && !CurrentExperience))
	{
		return;
	}

	CurrentExperience = GetDefault<ULyraExperienceDefinition>(AssetClass);
	StartExperienceLoad();
}

// 客户端收到服务端选定的体验后，从相同入口开始加载。
void ULyraExperienceManagerComponent::OnRep_CurrentExperience()
{
	StartExperienceLoad();
}

// 先设置状态，再请求本机所需的资源包。缓存命中时也要走同一完成入口。
void ULyraExperienceManagerComponent::StartExperienceLoad()
{
	check(CurrentExperience && LoadState == ELyraExperienceLoadState::Unloaded);
	LoadState = ELyraExperienceLoadState::Loading;

	// 单机和编辑器可以同时使用客户端和服务端资源。
	const ENetMode OwnerNetMode = GetOwner()->GetNetMode();
	// 资源包名沿用 GameFeatures 提供的客户端与服务端约定。
	TArray<FName> BundlesToLoad;
	if (GIsEditor || OwnerNetMode != NM_DedicatedServer)
	{
		BundlesToLoad.Add(UGameFeaturesSubsystemSettings::LoadStateClient);
	}
	if (GIsEditor || OwnerNetMode != NM_Client)
	{
		BundlesToLoad.Add(UGameFeaturesSubsystemSettings::LoadStateServer);
	}

	// 只请求当前体验的资源包，不清空已有资源包。
	TSharedPtr<FStreamableHandle> Handle = ULyraAssetManager::Get().ChangeBundleStateForPrimaryAssets(
		{ CurrentExperience->GetPrimaryAssetId() }, BundlesToLoad, {}, false,
		FStreamableDelegate(), FStreamableManager::AsyncLoadHighPriority);

	// 未产生异步请求或资源已经在内存时，直接进入完成流程。
	if (!Handle.IsValid() || Handle->HasLoadCompleted())
	{
		OnExperienceLoadComplete();
	}
	else
	{
		Handle->BindCompleteDelegate(FStreamableDelegate::CreateUObject(this, &ThisClass::OnExperienceLoadComplete));
	}
}

// S02 只加载体验数据，后续的功能插件激活会接在这个位置。
void ULyraExperienceManagerComponent::OnExperienceLoadComplete()
{
	OnExperienceFullLoadCompleted();
}

// 先标记完成，让监听者在回调里就能安全读取体验，再清空这一批委托。
void ULyraExperienceManagerComponent::OnExperienceFullLoadCompleted()
{
	LoadState = ELyraExperienceLoadState::Loaded;
	OnExperienceLoaded.Broadcast(CurrentExperience);
	OnExperienceLoaded.Clear();
}

// 早到的玩家等待广播，晚到的玩家立即收到当前配置。
void ULyraExperienceManagerComponent::CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate&& Delegate)
{
	if (IsExperienceLoaded())
	{
		Delegate.Execute(CurrentExperience);
	}
	else
	{
		OnExperienceLoaded.Add(MoveTemp(Delegate));
	}
}

// 调用方先通过 IsExperienceLoaded 判断，再读取当前体验。
const ULyraExperienceDefinition* ULyraExperienceManagerComponent::GetCurrentExperienceChecked() const
{
	check(IsExperienceLoaded());
	return CurrentExperience;
}

// 选中体验与完成加载是两个时刻，两项都满足才允许出生。
bool ULyraExperienceManagerComponent::IsExperienceLoaded() const
{
	return LoadState == ELyraExperienceLoadState::Loaded && CurrentExperience != nullptr;
}
