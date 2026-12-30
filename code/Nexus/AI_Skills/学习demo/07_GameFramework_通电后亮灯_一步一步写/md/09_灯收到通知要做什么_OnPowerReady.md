# 09 · 灯收到通知后做什么？

[学习目录](./学习目录.md) · [上一步 08](./08_把两个阶段连起来_开局为什么停住.md)

电源已经能判断有没有电了。现在换到灯这一边，先写**收到通知之后要执行什么**。

## 1. 在灯类里声明回调

打开 `InitStateLamp.h`，往下找 `class LYRAGAME_API AInitStateLamp : public AActor`。在这个类的 `private:` 下面、`Power` 的注释上面新增。

```cpp
    // 管理器传入本次状态变化的信息。点亮本灯，无返回值。
    void OnPowerReady(const FActorInitStateChangedParams& Params);
```

“回调”就是我们先写好一个方法，稍后把它交给管理器，等条件满足时由管理器调用。这里的 `OnPowerReady` 是我们取的名字，UE 不会因为名字里有 `On` 就自动执行它。

参数类型的前置声明由第 03 步引入的 [初始化接口头文件](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L12) 提供。

## 2. 在 .cpp 顶部引入通知参数的定义

在 `InitStateLamp.cpp` 的 `#include "InitStateLamp.h"` 下面插入。

```cpp
// 引入管理器发送的状态变化信息 FActorInitStateChangedParams。
#include "Components/GameFrameworkComponentDelegates.h"
```

## 3. 在 .cpp 末尾写出回调

```cpp
// 管理器记录新阶段后调用。Params 是这次变化的信息，无返回值。
void AInitStateLamp::OnPowerReady(const FActorInitStateChangedParams& Params)
{
    // 订阅时已经指定了灯、功能和目标阶段，这里直接开灯。
    Light->SetVisibility(true);
}
```

[第 01 步](./01_先创建一盏关着的灯.md) 用 `Light->SetVisibility(false)` 把光源关着，这里把同一个光源的可见性改成 `true`。`Light` 是灯类的成员，所以这句写进 `AInitStateLamp`。

## 4. Params 是谁给的？

等第 10 步订阅完成后，管理器会根据状态记录构造 [FActorInitStateChangedParams](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkComponentDelegates.h#L19)。假设收到的是灯 A 的电源就绪通知。

| `Params` 里面的成员 | 这次的值 |
|---|---|
| `OwningActor` | 灯 A |
| `FeatureName` | `LampPower` |
| `Implementer` | 灯 A 身上的电源组件 |
| `FeatureState` | `InitState.DataAvailable` |

`const ...&` 表示只读引用，不用复制整份信息。这个方法没有输出参数，返回 `void`。下一步订阅时会筛选灯、功能和阶段，因此回调里只保留开灯这一句。

**到这里灯仍然不会亮。** 我们写好了“收到通知做什么”，管理器还不知道该通知谁。

对照 [06 的声明](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.h#L67) 和 [回调实现](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L119)。

---

[下一步 10 · 灯怎样订阅自己电源的通知？](./10_灯的BeginPlay_向管理器订阅通知.md)
