# 模块化角色父类

[回到第 06 课](../../../../../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../../../../../课堂记录/00_课堂目录.md)

**文件位置**　`Plugins/ModularGameplayActors/Source/ModularGameplayActors/Public/ModularCharacter.h`

继承 ACharacter，保留引擎已经创建的胶囊与移动组件。MODULARGAMEPLAYACTORS_API 让另一个模块 Myra 可以继承这个类。

```cpp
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
```

三个 override 由引擎在生命周期中调用。本课保留原版父类名和职责，教学版使用整类导出，省去原版按方法导出的宏。

[下载本课配套源码](../../../../../课堂记录/配套/06_ModularGameplayActors.zip)

