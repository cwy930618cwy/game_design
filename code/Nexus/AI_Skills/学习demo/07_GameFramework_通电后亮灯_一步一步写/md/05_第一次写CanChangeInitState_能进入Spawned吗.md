# 05 · 电源能进入 Spawned 吗？

[学习目录](./学习目录.md) · [上一步 04](./04_电源OnRegister_向管理器登记.md)

[答疑 · 先拆开 if 和两个 return，为什么阶段是空的反而能进入 Spawned？](./05_答疑_为什么当前阶段为空却能进入Spawned_逐句读懂if和return.md)

[答疑 · 谁调用 CanChangeInitState？怎么用它？](./05_答疑_谁调用CanChangeInitState_怎么用.md)

上一步登记完，电源的阶段还是空的。这一步只写一个判断，回答“现在能进入 `Spawned` 吗？”

## 1. 先在电源类里声明判断方法

打开 `InitStateLamp.h`。在 `ULampPowerComponent` 的 `public:` 下面，紧接着 `GetFeatureName()` 声明写入这几行。保留后面的 `protected:`。

```cpp
    // UE 传入管理器、当前阶段、目标阶段。返回 true 表示允许这次切换。
    virtual bool CanChangeInitState(UGameFrameworkComponentManager* Manager,
        FGameplayTag CurrentState, FGameplayTag DesiredState) const override;
```

这三个参数由 UE 的初始化接口传进来。先用灯 A 第一次进入 `Spawned` 的情况代入。

| 入参 | 这次拿到的值 | 谁提供 |
|---|---|---|
| `Manager` | 当前游戏实例的组件管理器 | UE 根据灯 A 查到。本步只用后两个参数，但重写时要保留完整签名。 |
| `CurrentState` | 空标签 | UE 读取管理器中灯 A 的 `LampPower` 记录。 |
| `DesiredState` | `InitState.Spawned` | 下一步你在 `BeginPlay` 里传入。 |

无输出参数。返回的 `bool` 只回答是否允许。

## 2. 让 .cpp 认识 Spawned

在 `InitStateLamp.cpp` 顶部，放在 `#include "Components/PointLightComponent.h"` 下面。

```cpp
// 复用 LyraGame 已定义的初始化标签。
#include "LyraGameplayTags.h"
```

你可以在 [Nexus 的 LyraGameplayTags.cpp 第 9 行](../../../../Source/LyraGame/LyraGameplayTags.cpp#L9) 看到 `InitState_Spawned` 对应 `InitState.Spawned`。不用再创建标签。

## 3. 在 .cpp 文件末尾加上第一条规则

```cpp
// UE 传入管理器、当前阶段和目标阶段，返回值交给 UE 的 if 判断。
bool ULampPowerComponent::CanChangeInitState(UGameFrameworkComponentManager* Manager,
    FGameplayTag CurrentState, FGameplayTag DesiredState) const
{
    // 第一次进入 Spawned，只要有所属 Actor 就允许。
    if (!CurrentState.IsValid() && DesiredState == LyraGameplayTags::InitState_Spawned)
    {
        return GetOwner() != nullptr;
    }

    // 其他请求暂时都拒绝。第 07 步会在这句前面加一条规则。
    return false;
}
```

把第一个 `if` 用人话读一遍。

```text
!CurrentState.IsValid()      当前还没有有效阶段吗？  是
DesiredState == …Spawned    这次想进入 Spawned 吗？ 是
两项都满足，进入大括号
GetOwner() != nullptr        电源挂在灯上了吗？      是 → 返回 true
```

`GetOwner()` 是组件已有的方法。这里返回挂着它的灯。`nullptr` 表示空指针，`!=` 表示不等于。只要能找到灯，这次就允许通过。电源此时还可以没电。

**刚写完这一课，谁调用它了？** 我们还没有写发起请求的那行。下一步把调用者补上。

对照 [06 的第一条规则](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L65)。下半段供电判断先不抄。

---

[下一步 06 · 谁来发起第一次检查？](./06_电源BeginPlay_谁发起第一次检查.md)
