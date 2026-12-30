# InitStateLamp.cpp · 谁调用了 OnPowerReady？

[先看亮灯图](../../../00_从没电到亮灯_谁在改状态.md) · [打开实现文件](../../../../Source/LyraGame/Tests/InitStateLamp.cpp) · [电源和灯各自保存什么](./InitStateLamp.h.md)

## 1. 先看调用顺序

代码里有两个 `BeginPlay`。UE 先进入[灯的第 86 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L86)，执行 `Super::BeginPlay()`。在[父类第 4754 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Engine/Private/Actor.cpp#L4754)，UE 会调用组件的 `BeginPlay`。等组件执行完，才回到灯的第 92 行。

| 顺序 | 在示例里看哪一行 | 谁接着执行 |
|---|---|---|
| ① 登记 | [第 28 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L28) | [UE 接口第 182 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L182) 让管理器登记这盏灯的电源，当前阶段还是空的。 |
| ② 请求进入 `Spawned` | [第 45 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L45) | [UE 第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L84) 调用 [第 69～71 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L69)。有所属灯，返回 `true`，通过检查。 |
| ③ 请求进入 `DataAvailable` | [第 48、61 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L48) | [UE 第 122 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L122) 调用 [第 75～78 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L75)。没电，返回 `false`，状态没变。 |
| ④ 订阅 | [第 99 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L99) | 管理器保存回调。目前只到 `Spawned`，先不开灯。 |
| ⑤ 两秒后通电 | [第 107 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L107) | 计时器调用 [SupplyPower 第 111 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L111)，赋值后再执行第 ③ 步。 |
| ⑥ 再次检查 | [第 78 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L78) | 现在返回 `true`，[UE 第 128～134 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L128) 先调用切换处理，再让管理器更新记录。 |
| ⑦ 开灯 | [第 119～122 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L119) | 管理器调用灯的 `OnPowerReady`，灯把点光源设为可见。 |

电源没有重写 `HandleChangeInitState`，所以第 ⑥ 步沿用 [UE 第 50 行的空实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L50)。开灯特意放在第 ⑦ 步，这时管理器已经写好了新阶段。

## 2. 灯怎样告诉管理器要调用哪个方法？

[第 99～104 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L99) 调用 [RegisterAndCallForActorInitState](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L877)。按参数顺序读一遍。

| 传入的值 | 管理器怎么用 |
|---|---|
| `this` | 只看这一个灯 Actor。 |
| `Power->GetFeatureName()` | 只看它身上叫 `LampPower` 的功能。 |
| `LyraGameplayTags::InitState_DataAvailable` | 到达这个阶段或更晚阶段时通知。本例只有两个阶段。 |
| `FActorInitStateChangedDelegate::CreateUObject(this, &AInitStateLamp::OnPowerReady)` | 记住“哪一个对象、哪一个方法”。这里只登记，方法名后面没有调用括号。 |
| `true` | 登记时立刻检查一次，已经满足就补发通知。这里开局还没电，继续等。 |

上面五项都是输入，没有出参。返回的 `FDelegateHandle` 保存在 `PowerChangedHandle`，方便离场时取消。

## 3. 管理器具体在哪一行发通知？

```text
ContinueInitStateChain 第 131 行
  └─ Manager->ChangeFeatureInitState(...)
       ├─ 第 809 行    写入 DataAvailable
       └─ 第 812 行    ProcessFeatureStateChange，把变化放入队列
            └─ 第 1057 行   CallFeatureStateDelegates，寻找订阅
                 ├─ 第 1080 行   筛选功能名和阶段
                 └─ 第 1117 行   Execute，执行登记时保存的回调
                      └─ 回到示例第 119 行 OnPowerReady
```

直接打开管理器源码看 [写入进度](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809)、[处理队列](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L1057)、[筛选监听者](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L1080) 和 [执行回调](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L1117)。

## 4. 两秒是在哪里指定的？

[第 107 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L107) 的 `SetTimer` 依次传入计时句柄、目标电源组件、到点要调用的 `SupplyPower`、等待秒数 `2.f`、是否循环 `false`。第一个参数是可写引用，计时器管理器会把句柄写回，方法本身返回 `void`。

[灯离场时](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L126) 清掉计时器并取消订阅。[电源组件离场时](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L140) 注销自己的记录。两处 `EndPlayReason` 都由 UE 传入，再原样交给父类。
