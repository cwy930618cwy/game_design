// 同一个头文件被多次包含时，只展开一次。
#pragma once

// 引入普通组件的父类。电源只需要记住有没有电。
#include "Components/ActorComponent.h"

// 引入 UE 现有的初始化接口，电源将使用它登记和切换阶段。
#include "Components/GameFrameworkInitStateInterface.h"

// 引入 UE 的基础类型和宏。
#include "CoreMinimal.h"

// 引入计时句柄类型，供灯在离场时取消计时。
#include "Engine/TimerHandle.h"

// 下一段要继承 AActor，在这里引入它的定义。
#include "GameFramework/Actor.h"

// UE 根据当前头文件名生成的配套文件，放在所有 include 的最后。
#include "InitStateLamp.generated.h"

// 先告诉编译器，UPointLightComponent 是一个类。
class UPointLightComponent;

// 电源仍是一个普通组件，同时接入 UE 的初始化接口。
UCLASS()
class LYRAGAME_API ULampPowerComponent : public UActorComponent, public IGameFrameworkInitStateInterface
{
    // 接入 UE 为电源类生成的代码。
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
    // 每个电源各记一份供电情况，默认没电。
    bool bHasPower = false;
};

// 定义一种能放到关卡里的 Actor，名字叫 AInitStateLamp。
UCLASS()
class LYRAGAME_API AInitStateLamp : public AActor
{
    // 让 UE 为这个类生成的代码接入这里。
    GENERATED_BODY()

public:
    // UE 构造灯时调用。没有参数，构造函数没有返回值。
    AInitStateLamp();

protected:
    // UE 开始游戏时调用。灯在这里登记监听，无参数，无返回值。
    virtual void BeginPlay() override;

    // UE 传入离场原因。取消计时和监听，无返回值。
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    // 保存属于这盏灯的点光源，在构造函数里赋值。
    UPROPERTY(VisibleAnywhere, Category = "Lamp")
    TObjectPtr<UPointLightComponent> Light;

    // 管理器返回的监听句柄，离场时用来取消本次订阅。
    FDelegateHandle PowerChangedHandle;

    // 计时器管理器写入的句柄，提前离场时用来取消通电。
    FTimerHandle PowerTimer;

    // 管理器传入本次状态变化的信息。点亮本灯，无返回值。
    void OnPowerReady(const FActorInitStateChangedParams& Params);

    // 保存这盏灯的电源组件，由灯的构造函数赋值。
    UPROPERTY(VisibleAnywhere, Category = "Lamp")
    TObjectPtr<ULampPowerComponent> Power;
};