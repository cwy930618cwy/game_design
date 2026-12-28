#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

// ModularGameplayActors 提供已经会自动登记的角色父类。
#include "ModularCharacter.h"

// ModularGameplay 提供管理器和请求句柄。
#include "Components/GameFrameworkComponentManager.h"

// UE 自带的点光源组件。
#include "Components/PointLightComponent.h"
#include "ModularLightDemo.generated.h"

// 教学用的活动开关。关卡里放一个，就能给所有符合条件的角色加灯。
UCLASS()
class LYRAGAME_API AModularLightDemo : public AActor
{
    GENERATED_BODY()

protected:
    // 游戏开始时由 UE 调用。无入参，无返回值。
    virtual void BeginPlay() override
    {
        Super::BeginPlay();

        // this 是关卡里的活动开关。通过它找到当前游戏的组件管理器。
        if (auto* Manager = UGameFrameworkComponentManager::GetForActor(this))
        {
            // 保存这次请求。先出生和后出生的角色都能收到灯。
            LightRequest = Manager->AddComponentRequest(
                AModularCharacter::StaticClass(),    // [入] 给谁加？这个角色类及其子类。
                UPointLightComponent::StaticClass() // [入] 加什么？每个角色一盏点光源。
            );
        }
    }

    // 活动开关离场时由 UE 调用。EndPlayReason 是引擎传入的离场原因。
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override
    {
        // 释放本例保存的唯一请求，管理器收回这次添加的灯。
        LightRequest.Reset();
        Super::EndPlay(EndPlayReason);
    }

private:
    // [返回值存这里] 保存请求句柄，让请求在 BeginPlay 结束后继续生效。
    TSharedPtr<FComponentRequestHandle> LightRequest;
};
