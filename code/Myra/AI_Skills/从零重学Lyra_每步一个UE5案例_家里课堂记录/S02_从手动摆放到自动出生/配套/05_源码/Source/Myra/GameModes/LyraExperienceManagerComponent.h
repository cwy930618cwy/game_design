#pragma once

#include "Components/GameStateComponent.h"
#include "LyraExperienceManagerComponent.generated.h"

class ULyraExperienceDefinition;

// 体验加载完成时通知一次；入参是加载好的体验。
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLyraExperienceLoaded, const ULyraExperienceDefinition*);

// 挂在 GameState 上，按主资产 ID 加载体验并广播加载完成。
UCLASS()
class MYRA_API ULyraExperienceManagerComponent : public UGameStateComponent
{
    GENERATED_BODY()
public:
    // 按主资产 ID 同步加载体验蓝图类，取出它的类默认对象。
    void SetCurrentExperience(FPrimaryAssetId ExperienceId);
    // 体验已加载就立即执行委托，否则登记等待。
    void CallOrRegister_OnExperienceLoaded(FOnLyraExperienceLoaded::FDelegate&& Delegate);
    // 取当前体验；未加载完成时断言。
    const ULyraExperienceDefinition* GetCurrentExperienceChecked() const;
    // 当前体验是否已加载完成。
    bool IsExperienceLoaded() const;
private:
    // 当前生效的体验（类默认对象）。
    UPROPERTY()
    TObjectPtr<const ULyraExperienceDefinition> CurrentExperience;
    // 体验加载完成委托。
    FOnLyraExperienceLoaded OnExperienceLoaded;
};
