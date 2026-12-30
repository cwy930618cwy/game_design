# 登记角色、通知就绪和撤销登记

[回到第 06 课](../../../../../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../../../../../课堂记录/00_课堂目录.md)

**文件位置**　`Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularCharacter.cpp`

组件管理器需要知道哪些角色愿意接收扩展。this 就是当前这一名角色。开始、结束游戏时 UE 会调用下方方法。

```cpp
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
```

登记、发送事件和移除登记分属三个时刻。这里不会生成外形，也不会处理 W 键。

[下载本课配套源码](../../../../../课堂记录/配套/06_ModularGameplayActors.zip)

