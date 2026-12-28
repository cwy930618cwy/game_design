#pragma once

#include "Components/PawnComponent.h"
#include "Components/GameFrameworkComponentManager.h"
#include "HeroLightDemoComponent.generated.h"

// 挂在玩家身上的开关。蓝图把 F 键的按下和松开分别接到两个方法。
UCLASS(ClassGroup=(Demo), meta=(BlueprintSpawnableComponent, DisplayName="Hero Light Demo"))
class LYRAGAME_API UHeroLightDemoComponent : public UPawnComponent
{
    GENERATED_BODY()

public:
    // 按下 F 时由角色蓝图调用。无入参，无返回值。
    UFUNCTION(BlueprintCallable, Category="Demo|Light")
    void TurnLightOn();

    // 松开 F 时由角色蓝图调用。无入参，无返回值。
    UFUNCTION(BlueprintCallable, Category="Demo|Light")
    void TurnLightOff();

protected:
    // 如果玩家按着 F 就离场，UE 会传入离场原因，在这里收回灯。
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    // 保存开灯时返回的请求。松开 F 时，用同一份请求撤销这次加灯。
    TSharedPtr<FComponentRequestHandle> LightRequest;
};
