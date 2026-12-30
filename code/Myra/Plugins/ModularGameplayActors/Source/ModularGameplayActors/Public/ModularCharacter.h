#pragma once

#include "GameFramework/Character.h"
#include "ModularCharacter.generated.h"

// 在引擎角色的生命周期中接入组件管理器，允许蓝图继续继承。
UCLASS(Blueprintable)
class MODULARGAMEPLAYACTORS_API AModularCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    // 引擎在初始化组件前调用，登记当前角色。
    virtual void PreInitializeComponents() override;

    // 引擎在角色开始游戏时调用，发出角色就绪事件。
    virtual void BeginPlay() override;

    // 引擎给出退出原因，角色撤销登记后把原因传给父类。
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
};
