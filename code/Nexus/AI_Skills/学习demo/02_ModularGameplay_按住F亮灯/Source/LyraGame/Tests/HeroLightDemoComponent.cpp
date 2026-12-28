#include "HeroLightDemoComponent.h"
#include "DemoPointLightComponent.h"
#include "ModularCharacter.h"

// 蓝图的 F → Pressed 接到这里。按一次，只发出一份加灯请求。
void UHeroLightDemoComponent::TurnLightOn()
{
    // 已经开灯时，跳过重复的按下事件。
    if (LightRequest.IsValid())
    {
        return;
    }

    // GetOwner() 就是挂着开关的玩家角色。用它找到当前游戏的管理器。
    if (auto* Manager = UGameFrameworkComponentManager::GetForActor(GetOwner()))
    {
        // 管理器接收两个类，返回一份请求句柄。
        LightRequest = Manager->AddComponentRequest(
            AModularCharacter::StaticClass(),       // 给谁加？所有已登记的这类角色及其子类。
            UDemoPointLightComponent::StaticClass() // 加什么？每个角色头顶一盏蓝灯。
        );
    }
}

// 蓝图的 F → Released 接到这里。释放请求，管理器收回本次添加的灯。
void UHeroLightDemoComponent::TurnLightOff()
{
    LightRequest.Reset();
}

// UE 在角色离场时调用，复用松开 F 的关灯逻辑。
void UHeroLightDemoComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    TurnLightOff();
    Super::EndPlay(EndPlayReason);
}
