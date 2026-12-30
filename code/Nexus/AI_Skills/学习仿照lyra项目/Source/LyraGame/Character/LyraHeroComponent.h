// 版权归 Epic Games 所有，保留所有权利。
// 防止重复包含。
#pragma once

// 与角色扩展组件使用同一套初始化接口。
#include "Components/GameFrameworkInitStateInterface.h"
// 提供 UPawnComponent 和取回 Pawn 的方法。
#include "Components/PawnComponent.h"
// 第 53 课写的映射行类型。
#include "GameFeatures/GameFeatureAction_AddInputContextMapping.h"
// 本文件的反射声明，放在包含区末尾。
#include "LyraHeroComponent.generated.h"

// 增强输入传给回调的动作值，后面按引用接收。
struct FInputActionValue;

// 允许创建子蓝图，也允许在蓝图的组件树里添加此组件。
UCLASS(Blueprintable, Meta=(BlueprintSpawnableComponent))
class LYRAGAME_API ULyraHeroComponent : public UPawnComponent, public IGameFrameworkInitStateInterface
{
    // 接入 UE 反射代码。
    GENERATED_BODY()

public:
    // UE 创建组件时提供初始化器，交给父类。
    ULyraHeroComponent(const FObjectInitializer& ObjectInitializer);

    // 登记和查询时，区分当前角色的 Hero 与 PawnExtension。
    static const FName NAME_ActorFeatureName;

    // 初始化接口调用。无入参或出参，返回本组件的功能名。
    virtual FName GetFeatureName() const override { return NAME_ActorFeatureName; }

    // 管理器传来当前状态和目标状态，返回依赖是否已经满足。
    virtual bool CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const override;

    // 其他组件进入新状态时，Params 提供功能名和新状态。
    virtual void OnActorInitStateChanged(const FActorInitStateChangedParams& Params) override;
    // 按游戏实例登记的顺序，前进到当前能到达的最远状态。
    virtual void CheckDefaultInitialization() override;
    // 本地按键绑定完成后发给控制器与角色的扩展事件名。
    static const FName NAME_BindInputsNow;
    // 引擎在许可通过后、管理器写入新阶段前调用，处理本次转换。
    virtual void HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) override;
    // 供输入扩展查询。无入参和出参，返回英雄组件是否已完成第一轮输入绑定。
    bool IsReadyToBindInputs() const { return bReadyToBindInputs; }

protected:
    // 组件注册时向初始化系统登记。
    virtual void OnRegister() override;

    // 开始游戏时订阅其他组件的状态变化。
    virtual void BeginPlay() override;

    // 离场时撤销登记，离场原因由引擎传入。
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    // 引擎创建的玩家输入组件负责保存绑定，英雄组件提供回调。
    virtual void InitializePlayerInput(UInputComponent* PlayerInputComponent);
    // 读取动作值的左右和前后分量，沿控制器的水平方向移动。
    void Input_Move(const FInputActionValue& InputActionValue);
    // 读取鼠标每帧的水平和垂直增量，更新控制器朝向。
    void Input_LookMouse(const FInputActionValue& InputActionValue);
    // 读取摇杆的方向和幅度，按时间换算转角。
    void Input_LookStick(const FInputActionValue& InputActionValue);

    // 蓝图里填写的映射列表，每个元素就是第 53 课的一行。
    UPROPERTY(EditAnywhere, Category="Input")
    TArray<FInputMappingContextAndPriority> DefaultInputMappings;

    // 输入绑定完成后置为真，供扩展功能查询。
    bool bReadyToBindInputs = false;
};
