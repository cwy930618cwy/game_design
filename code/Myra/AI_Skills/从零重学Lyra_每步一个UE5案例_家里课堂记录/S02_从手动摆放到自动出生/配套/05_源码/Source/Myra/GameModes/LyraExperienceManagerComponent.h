#pragma once

#include "Components/GameStateComponent.h"
#include "LyraExperienceManagerComponent.generated.h"

class ULyraExperienceDefinition;

// 对照 Lyra Source/LyraGame/GameModes/LyraExperienceManagerComponent.h:16, 18-27, 29-30, 47-79, 82-103。
// Myra 去掉了 ILoadingProcessInterface、GameFeatures、ActionSets、复制与优先级委托，
// 保留加载状态机与 OnExperienceLoaded 广播，写法与 Lyra 对齐。
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLyraExperienceLoaded, const ULyraExperienceDefinition*);

enum class ELyraExperienceLoadState
{
    Unloaded,
    Loading,
    LoadingGameFeatures,
    LoadingChaosTestingDelay,
    ExecutingActions,
    Loaded,
    Deactivating
};

UCLASS()
class MYRA_API ULyraExperienceManagerComponent final : public UGameStateComponent
{
    GENERATED_BODY()
public:
    ULyraExperienceManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    // Tries to set the current experience, either a UI or gameplay one
    void SetCurrentExperience(FPrimaryAssetId ExperienceId);

    // Ensures the delegate is called once the experience has been loaded
    void CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate&& Delegate);

    // This returns the current experience if it is fully loaded, asserting otherwise
    const ULyraExperienceDefinition* GetCurrentExperienceChecked() const;

    // Returns true if the experience is fully loaded
    bool IsExperienceLoaded() const;

    //~UObject interface
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    //~End of UObject interface
private:
    UFUNCTION()
    void OnRep_CurrentExperience();

    void StartExperienceLoad();
    void OnExperienceLoadComplete();
    void OnExperienceFullLoadCompleted();

private:
    UPROPERTY(ReplicatedUsing=OnRep_CurrentExperience)
    TObjectPtr<const ULyraExperienceDefinition> CurrentExperience;

    ELyraExperienceLoadState LoadState = ELyraExperienceLoadState::Unloaded;

    /** Delegate called when the experience has finished loading */
    FOnLyraExperienceLoaded OnExperienceLoaded;
};
