#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Components/GameFrameworkInitStateInterface.h"
#include "Engine/TimerHandle.h"
#include "GameFramework/Actor.h"
#include "InitStateLamp.generated.h"

// 灯泡用 UE 自带的点光源，具体定义在 .cpp 里引入。
class UPointLightComponent;

// 电源只负责判断有没有电。它不知道谁在等电，也不需要持有灯泡。
UCLASS()
class LYRAGAME_API ULampPowerComponent : public UActorComponent, public IGameFrameworkInitStateInterface
{
    GENERATED_BODY()

public:
    // 管理器和灯都用这个名称找到电源。无入参，返回功能名。
    virtual FName GetFeatureName() const override;

    // UE 传入管理器、当前阶段、目标阶段。返回 true 表示允许这次切换。
    virtual bool CanChangeInitState(UGameFrameworkComponentManager* Manager,
        FGameplayTag CurrentState, FGameplayTag DesiredState) const override;

    // 开局和通电时各检查一次。无参数，无返回值。
    virtual void CheckDefaultInitialization() override;

    // 一次性计时器到点后调用。无参数，无返回值。
    void SupplyPower();

protected:
    // UE 注册组件时调用。无参数，无返回值。
    virtual void OnRegister() override;

    // UE 开始游戏时调用。无参数，无返回值。
    virtual void BeginPlay() override;

    // UE 传入离场原因。注销电源记录，无返回值。
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    // 电源的实际条件。开局没电，收到 SupplyPower 后才有电。
    bool bHasPower = false;
};

// 把这一盏灯放进关卡即可。它向管理器订阅自己身上电源的就绪通知。
UCLASS()
class LYRAGAME_API AInitStateLamp : public AActor
{
    GENERATED_BODY()

public:
    // UE 创建灯时调用。无参数，构造函数没有返回值。
    AInitStateLamp();

protected:
    // UE 开始游戏时调用。订阅通知并启动计时器，无参数，无返回值。
    virtual void BeginPlay() override;

    // UE 传入离场原因。取消计时和监听，无返回值。
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    // 管理器传入本次状态变化的信息。点亮本灯，无返回值。
    void OnPowerReady(const FActorInitStateChangedParams& Params);

    // 构造时创建的电源。每盏灯有自己的一份。
    UPROPERTY(VisibleAnywhere, Category = "Lamp")
    TObjectPtr<ULampPowerComponent> Power;

    // 构造时创建的点光源。收到通知以前保持关闭。
    UPROPERTY(VisibleAnywhere, Category = "Lamp")
    TObjectPtr<UPointLightComponent> Light;

    // 管理器返回的监听句柄，离场时用来取消本次订阅。
    FDelegateHandle PowerChangedHandle;

    // 计时器管理器写入的句柄，提前离场时用来取消通电。
    FTimerHandle PowerTimer;
};
