# 12 · 谁在两秒后调用 SupplyPower？

[学习目录](./学习目录.md) · [上一步 11](./11_电源SupplyPower_通电后主动再问一次.md)

上一步电源已经能处理通电。今天给灯加一个一次性计时器。**计时器只负责叫电源执行 `SupplyPower`，开灯仍由管理器通知。**

## 1. 先给灯留一个计时句柄

打开 `InitStateLamp.h`。在 `#include "Components/GameFrameworkInitStateInterface.h"` 之后、`#include "GameFramework/Actor.h"` 之前加上。

```cpp
// 引入计时句柄类型，供灯在离场时取消计时。
#include "Engine/TimerHandle.h"
```

往下找 `AInitStateLamp` 的 `private:`。在 `FDelegateHandle PowerChangedHandle;` 下面加上。

```cpp
    // 计时器管理器写入的句柄，提前离场时用来取消通电。
    FTimerHandle PowerTimer;
```

`PowerChangedHandle` 对应管理器的一次订阅，`PowerTimer` 对应计时器安排的一次调用。离场时要分别处理。

## 2. 在 .cpp 顶部引入计时器管理器

在 `#include "LyraGameplayTags.h"` 下面添加。

```cpp
// 引入 FTimerManager 的 SetTimer 和 ClearTimer。
#include "TimerManager.h"
```

## 3. 找到灯的 BeginPlay，在订阅后设置计时器

打开 `InitStateLamp.cpp`，找 **`void AInitStateLamp::BeginPlay()`**。在订阅代码最后的 `true);` 下面、方法结束的 `}` 上面写这句。

```cpp
    // 两秒后只调用一次电源的 SupplyPower。计时器不直接开灯。
    GetWorldTimerManager().SetTimer(PowerTimer, Power.Get(), &ULampPowerComponent::SupplyPower, 2.f, false);
```

这一行可以按五个输入位置读。对照 [UE 的 SetTimer 声明](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Public/TimerManager.h#L162)。

| 位置 | 值 | 谁来用 |
|---|---|---|
| 1 | `PowerTimer` | 可读写引用，计时器管理器把这次调用的句柄写回来。 |
| 2 | `Power.Get()` | 从 `TObjectPtr` 取出电源对象指针，指定这次调用发生在哪一个电源上。 |
| 3 | `&ULampPowerComponent::SupplyPower` | 指定到点后调用电源的哪个方法。 |
| 4 | `2.f` | 等待两秒游戏时间。省略单独的首次延迟时，首次使用这个间隔。 |
| 5 | `false` | 不循环，只触发一次。 |

`SetTimer` 返回 `void`。`GetWorldTimerManager()` 提供计时服务，`UGameFrameworkComponentManager` 负责电源的状态和通知。它们做的是两件事。

## 4. 现在能从头走通了

```text
开局      电源第一次检查失败 → 灯登记监听 → 灯设置计时器
两秒后    计时器调用 SupplyPower → 电源再次检查成功
随后      组件管理器记录 DataAvailable → 通知灯 → 灯打开光源
```

假设场上有灯 A 和灯 B。这次传入的是电源 A 的指针，计时器只调用电源 A。两盏灯可能同时亮，因为它们各自在开局设置了计时器。

这一课只是手写学习，文件在 `AI_Skills` 下不会自动运行。实际摆放方法在 [第 15 步](./15_如何放进关卡_对照Lyra原版.md)。

对照 [06 的计时器声明](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.h#L81) 和 [第 107 行设置计时器](../../06_GameFramework_通电后亮灯/Source/LyraGame/Tests/InitStateLamp.cpp#L107)。

---

[下一步 13 · 灯提前离场，计时器和订阅怎么办？](./13_离场清理_停止计时取消监听和注销电源.md)
