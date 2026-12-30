// 版权归 Epic Games 所有，保留所有权利。
#pragma once

#include "Components/GameFrameworkInitStateInterface.h"
#include "Components/PawnComponent.h"
#include "Character/LyraPawnData.h"
#include "LyraPawnExtensionComponent.generated.h"

// 手写版已有。UPawnComponent 负责找到角色，初始化接口负责登记、判断和通知。
UCLASS(BlueprintType)
class LYRAGAME_API ULyraPawnExtensionComponent : public UPawnComponent, public IGameFrameworkInitStateInterface
{
    // 接入 UE 生成的类信息。
    GENERATED_BODY()

public:
    // UE 传入当前对象的初始化器。无出参，构造函数没有返回值。
    ULyraPawnExtensionComponent(const FObjectInitializer& ObjectInitializer);

    // 手写版已有。功能名是 PawnExtension，管理器还会按角色区分记录。
    static const FName NAME_ActorFeatureName;

    // 手写版已有。接口登记和查进度时调用。无参数，返回功能名。
    virtual FName GetFeatureName() const override
    {
        return NAME_ActorFeatureName;
    }

    // 手写版已有第一条规则。UE 传入管理器、当前阶段、目标阶段。返回是否允许切换。
    virtual bool CanChangeInitState(UGameFrameworkComponentManager* Manager,
        FGameplayTag CurrentState, FGameplayTag DesiredState) const override;

    // Lyra 补充。管理器将同一角色上发生的变化传给 Params，无出参、无返回值。
    virtual void OnActorInitStateChanged(const FActorInitStateChangedParams& Params) override;

    // Lyra 补充。开局或条件变化后，从当前阶段继续检查。无参数、无返回值。
    virtual void CheckDefaultInitialization() override;

    // Lyra 补充。角色完成接管后通知组件重新检查。无参数、无返回值。
    void HandleControllerChanged();

protected:
    // 手写版已有。UE 注册组件时调用，无参数、无返回值。
    virtual void OnRegister() override;

    // 手写版已有。UE 开始运行组件时调用，无参数、无返回值。
    virtual void BeginPlay() override;

    // Lyra 补充。UE 传入离场原因，注销功能和监听，无出参、无返回值。
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    // 手写版已有。每个角色通过默认值或实例详情指定自己的数据资产。
    UPROPERTY(EditAnywhere, Category="Lyra|Pawn")
    TObjectPtr<const ULyraPawnData> PawnData;
};
