#pragma once

#include "Components/PointLightComponent.h"
#include "DemoPointLightComponent.generated.h"

// 管理器给每个符合条件的角色创建一盏这样的灯。灯只负责照明。
UCLASS()
class LYRAGAME_API UDemoPointLightComponent : public UPointLightComponent
{
    GENERATED_BODY()

public:
    // 创建灯时由 UE 传入初始化器，下面只设置演示用的外观。
    UDemoPointLightComponent(const FObjectInitializer& ObjectInitializer)
        : Super(ObjectInitializer)
    {
        // 灯跟随角色移动，放在胶囊体中心上方 130 厘米，避免藏在身体里。
        SetMobility(EComponentMobility::Movable);
        SetRelativeLocation(FVector(0.0f, 0.0f, 130.0f));

        // 让灯光偏蓝，在地面上容易和场景里的白光区分。
        SetLightColor(FLinearColor(0.05f, 0.35f, 1.0f));
        SetCastShadows(false);
    }
};
