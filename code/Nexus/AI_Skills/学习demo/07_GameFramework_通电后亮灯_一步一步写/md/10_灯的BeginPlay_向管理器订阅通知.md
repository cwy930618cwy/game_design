# 10 · 灯怎样订阅自己电源的通知？

[学习目录](./学习目录.md) · [上一步 09](./09_灯收到通知要做什么_OnPowerReady.md)

上一课写了 `OnPowerReady`。现在告诉管理器，**灯 A 等自己身上的 LampPower 到达 DataAvailable，到时候调用灯 A 的 OnPowerReady**。

## 1. 在灯类里留两个位置

打开 `InitStateLamp.h`，确认正在改 `AInitStateLamp`。在构造函数声明 `AInitStateLamp();` 下面、`private:` 上面插入。

```cpp
protected:
    // UE 开始游戏时调用。灯在这里登记监听，无参数，无返回值。
    virtual void BeginPlay() override;
```

然后在灯类的 `private:` 末尾，`TObjectPtr<UPointLightComponent> Light;` 下面加入。

```cpp
    // 管理器返回的监听句柄，离场时用来取消本次订阅。
    FDelegateHandle PowerChangedHandle;
```

`PowerChangedHandle` 保存的是这次订阅的凭据。第 13 步会用它取消监听。它和保存电源对象的 `Power` 是两个不同的变量。

## 2. 让 .cpp 认识管理器

在 `InitStateLamp.cpp` 顶部，紧接着 `#include "InitStateLamp.h"` 加入。

```cpp
// 引入组件管理器和用于订阅的原生委托类型。
#include "Components/GameFrameworkComponentManager.h"
```

## 3. 写灯的 BeginPlay

在 `ULampPowerComponent::CanChangeInitState` 结束后、灯的 `OnPowerReady` 上方的注释之前加下面的完整方法。本次先写到订阅。

```cpp
// UE 启动灯时调用。无参数，无返回值。
void AInitStateLamp::BeginPlay()
{
    // 父类会先运行组件的 BeginPlay，电源完成上面的第一次检查。
    Super::BeginPlay();

    // 取得这盏灯所在游戏实例的组件管理器。
    UGameFrameworkComponentManager* Manager = UGameFrameworkComponentManager::GetForActor(this);
    if (!Manager)
    {
        return;
    }

    // 只订阅自己身上 LampPower 达到 DataAvailable 的通知。
    PowerChangedHandle = Manager->RegisterAndCallForActorInitState(
        this,
        Power->GetFeatureName(),
        LyraGameplayTags::InitState_DataAvailable,
        FActorInitStateChangedDelegate::CreateUObject(this, &AInitStateLamp::OnPowerReady),
        true);
}
```

**文件里有两个 `BeginPlay` 是正常的。** 看 `::` 左边就知道现在在谁身上。

```text
AInitStateLamp::BeginPlay()              整盏灯开始游戏
    ├─ Super::BeginPlay()                进入 AActor 的实现
    │    └─ ULampPowerComponent::BeginPlay()
    │          └─ 首次查询，没电，停在 Spawned
    └─ 回到灯的方法，找到管理器，登记监听
```

[UE 的 AActor::BeginPlay](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Actor.cpp#L4754) 会调用组件的 `BeginPlay`。`GetForActor(this)` 里的 `this` 指当前灯，返回它所在游戏实例的管理器指针。拿不到指针时，`return;` 结束这次灯的开局处理。

## 4. 五个参数到底传给了谁？

[管理器的 RegisterAndCallForActorInitState](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L877) 按下表接收五个入参，无出参，返回监听句柄 `FDelegateHandle`。

| 顺序 | 你传进去的值 | 管理器怎么用 |
|---|---|---|
| 1 | `this` | 只关心当前灯 A。 |
| 2 | `Power->GetFeatureName()` | 只关心第 03 步给出的 `LampPower`。 |
| 3 | `InitState_DataAvailable` | 达到这个阶段或后续阶段时通知。本例只走到这个阶段。 |
| 4 | `FActorInitStateChangedDelegate::CreateUObject(...)` | 把接收对象 `this` 和方法地址 `&AInitStateLamp::OnPowerReady` 配成一对。 |
| 5 | `true` | 登记时立即查一次，已满足条件就补发通知。 |

第四项里写的是 `&AInitStateLamp::OnPowerReady`，没有跟调用括号。此处把要调用的方法交出去。真正执行时，管理器才会把 `Params` 传入。

**最后的 `true` 会让灯立刻亮吗？** 当前仍在 `Spawned`，还没达到 `DataAvailable`，所以只登记，继续等。

对照 [06 的灯 BeginPlay](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L86)。Lyra 里 [Hero 的监听](E:/ue5/LyraStarterGame5.6/LyraStarterGame/Source/LyraGame/Character/LyraHeroComponent.cpp#L211) 使用了接口封装，跟进 [UE 第 226 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L226) 就能看到同一个订阅方法。

---

[下一步 11 · 电源有电后，谁让它再检查一次？](./11_电源SupplyPower_通电后主动再问一次.md)
