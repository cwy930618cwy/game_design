# InitStateLamp.h · 哪个对象知道有没有电？

[先看亮灯图](../../../00_从没电到亮灯_谁在改状态.md) · [打开头文件](../../../../Source/LyraGame/Tests/InitStateLamp.h) · [下一篇，方法怎么接起来](./InitStateLamp.cpp.md)

这一个头文件声明两个类。放进关卡的是 [AInitStateLamp](../../../../Source/LyraGame/Tests/InitStateLamp.h#L50)。灯的[构造函数](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L10)会自动创建电源组件和点光源。

## 1. 电源保存什么？

[ULampPowerComponent 第 15 行](../../../../Source/LyraGame/Tests/InitStateLamp.h#L15) 继承了两个类型。

- `UActorComponent` 让它能挂在灯上，UE 会调用它的 `OnRegister`、`BeginPlay` 和 `EndPlay`。
- `IGameFrameworkInitStateInterface` 提供 [RegisterInitStateFeature、TryToChangeInitState 和 ContinueInitStateChain](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L52) 等方法。这些方法的实现已经在 UE 里了。

[第 45 行](../../../../Source/LyraGame/Tests/InitStateLamp.h#L45) 只有一个成员变量 `bHasPower`，初始值为 `false`。它表示实际有没有电。当前阶段存在管理器里，可以用接口提供的 [GetInitState()](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L40) 读取。

| 方法 | 谁调用 | 返回什么 |
|---|---|---|
| `GetFeatureName()` | 接口或订阅方 | 返回名称 `LampPower`，用来区分同一盏灯上的不同功能。 |
| `CanChangeInitState(...)` | UE 尝试切换时 | 返回 `bool`。三个参数分别是管理器、现在的阶段、想去的阶段。本例只判断后两个参数和本地条件。 |
| `CheckDefaultInitialization()` | 电源开局时、通电后 | 无返回值。把两个阶段交给 UE 依次检查。 |
| `SupplyPower()` | 灯设置的一次性计时器 | 无返回值。让条件成立，再发起检查。 |

## 2. 灯保存什么？

| [第 70～81 行](../../../../Source/LyraGame/Tests/InitStateLamp.h#L70) | 值从哪里来 | 拿来干什么 |
|---|---|---|
| `Power` | 构造函数创建的 `ULampPowerComponent` | 获得功能名，指定谁接收通电事件。 |
| `Light` | 构造函数创建的 `UPointLightComponent` | 改变这盏灯的照明。 |
| `PowerChangedHandle` | 组件管理器登记监听后返回 | 离场时取消这一次监听。 |
| `PowerTimer` | `SetTimer` 写入 | 灯提前离场时取消计时。 |

[第 67 行](../../../../Source/LyraGame/Tests/InitStateLamp.h#L67) 的 `OnPowerReady` 是灯收到通知时要执行的方法。它接收管理器传来的 `Params`，没有出参或返回值。`Params` 里有灯、功能名、电源组件和新阶段。这里订阅时已经筛选过，直接开灯即可。

## 3. 哪个对象是管理器？

两个类都没有创建管理器。UE 为游戏实例提供 [UGameFrameworkComponentManager](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkComponentManager.h#L90)。[灯第 92 行](../../../../Source/LyraGame/Tests/InitStateLamp.cpp#L92) 用自己去查，[电源使用的接口第 68 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L68) 用所属的灯去查，所以找到的是同一个管理器。
