// 版权归 Epic Games 所有，保留所有权利。
#include "ModularGameState.h"
#include "Components/GameFrameworkComponentManager.h"

// 先初始化父类，再向组件管理器登记当前对象。
void AModularGameStateBase::PreInitializeComponents()
{
	Super::PreInitializeComponents();
	UGameFrameworkComponentManager::AddGameFrameworkComponentReceiver(this);
}

// 允许扩展在父类开始游戏之前响应 GameActorReady。
void AModularGameStateBase::BeginPlay()
{
	UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(this, UGameFrameworkComponentManager::NAME_GameActorReady);
	Super::BeginPlay();
}

// 移除当前接收者，把引擎传入的离场原因交还父类。
void AModularGameStateBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UGameFrameworkComponentManager::RemoveGameFrameworkComponentReceiver(this);
	Super::EndPlay(EndPlayReason);
}
