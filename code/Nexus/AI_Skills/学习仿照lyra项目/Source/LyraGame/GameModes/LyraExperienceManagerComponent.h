// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Components/GameStateComponent.h"
#include "LyraExperienceManagerComponent.generated.h"

// 体验蓝图类的默认对象提供本局配置。
class ULyraExperienceDefinition;

// 体验就绪时向游戏模式和玩家状态传入同一份只读配置，监听者无返回值。
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLyraExperienceLoaded, const ULyraExperienceDefinition*);

// 记录整局体验的加载进度，角色自己的四个阶段仍由 S01 管理。
enum class ELyraExperienceLoadState
{
    // 还没有开始加载。
    Unloaded,
    // 正在等待体验引用的资源。
    Loading,
    // 可以通知游戏模式生成角色。
    Loaded
};

// 管理一次开局。服务端选体验，各端分别加载自己需要的资源。
UCLASS()
class LYRAGAME_API ULyraExperienceManagerComponent final : public UGameStateComponent
{
    GENERATED_BODY()

public:
    // 由游戏状态创建，ObjectInitializer 来自引擎。
    ULyraExperienceManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    // 游戏模式传入选定的主资产标识，首次设置时开始加载。无返回值。
    void SetCurrentExperience(FPrimaryAssetId ExperienceId);

    // 调用方传入一个回调，已就绪时立即执行，否则保存到加载完成。无返回值。
    void CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate&& Delegate);

    // 仅在已经就绪时调用。无入参，返回本局体验的只读指针。
    const ULyraExperienceDefinition* GetCurrentExperienceChecked() const;

    // 无入参，返回本机是否已经完成这局体验的加载。
    bool IsExperienceLoaded() const;

private:
    // 客户端收到当前体验后启动本地加载。无参数，无返回值。
    UFUNCTION()
    void OnRep_CurrentExperience();

    // 服务端设置后或客户端收到同步后请求资源。无参数，无返回值。
    void StartExperienceLoad();

    // 资源就绪后进入完成流程。无参数，无返回值。
    void OnExperienceLoadComplete();

    // 标记就绪并通知等待者。无参数，无返回值。
    void OnExperienceFullLoadCompleted();

    // 从服务端同步体验蓝图的默认对象。各端单独记录自己的加载进度。
    UPROPERTY(ReplicatedUsing=OnRep_CurrentExperience)
    TObjectPtr<const ULyraExperienceDefinition> CurrentExperience;

    // 新一局从未加载开始。
    ELyraExperienceLoadState LoadState = ELyraExperienceLoadState::Unloaded;

    // 保存体验就绪前登记的一次性通知。
    FOnLyraExperienceLoaded OnExperienceLoaded;
};