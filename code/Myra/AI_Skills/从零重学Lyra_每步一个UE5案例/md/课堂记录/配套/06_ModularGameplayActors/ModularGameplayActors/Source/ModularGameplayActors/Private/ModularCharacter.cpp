#include "ModularCharacter.h"
#include "Components/GameFrameworkComponentManager.h"

// 先执行父类的初始化，再把当前实例登记为组件接收者。
void AModularCharacter::PreInitializeComponents()
{
    Super::PreInitializeComponents();
    UGameFrameworkComponentManager::AddGameFrameworkComponentReceiver(this);
}

// 角色开始游戏时，向已注册的扩展通知本实例就绪。
void AModularCharacter::BeginPlay()
{
    UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(
        this, UGameFrameworkComponentManager::NAME_GameActorReady);
    Super::BeginPlay();
}

// 退出时先撤销接收者登记，保留引擎传入的退出原因。
void AModularCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    UGameFrameworkComponentManager::RemoveGameFrameworkComponentReceiver(this);
    Super::EndPlay(EndPlayReason);
}
