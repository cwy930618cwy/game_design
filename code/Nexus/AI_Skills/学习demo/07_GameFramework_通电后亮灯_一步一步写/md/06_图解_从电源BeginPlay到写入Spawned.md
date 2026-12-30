# 06 图解 · 从电源 BeginPlay 到管理器写入 Spawned

[回到第 06 步](./06_电源BeginPlay_谁发起第一次检查.md) · [打开大图](./06_电源第一次进入Spawned_调用图.png) · [学习目录](./学习目录.md)

先看图中 **② 和 ③ 之间的两根箭头**。上面那根是 UE 调用你的方法，下面那根是你的方法把 `true` 交回 UE。沿左下方的绿线走，就是灯 A 第一次进入 `Spawned` 的过程。

![电源在 BeginPlay 请求进入 Spawned，UE 调用电源的 CanChangeInitState。返回 true 时管理器写入新阶段，返回 false 时本次请求退出。](./06_电源第一次进入Spawned_调用图.png)

## 为什么你写的第 66 行，会跑到前面的第 53 行？

代码按调用关系执行。第 66 行先进入 UE 的方法，UE 又调用了你在文件前面定义的判断方法。沿着图点开下面几处就能看到这一来一回。

| 图中位置 | 打开哪一行 | 这时做了什么 |
|---|---|---|
| 登记完成 | [手写第 26 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L26) → [第 43 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L43) | 灯 A 创建电源。UE 注册组件时，电源登记功能 `LampPower`，阶段还是空的。 |
| ① 发起请求 | [手写第 61～66 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L61) | UE 调用电源的 `BeginPlay()`。你只传给 `TryToChangeInitState` 一个目标阶段 `Spawned`。 |
| ② 准备参数 | [UE 第 64～84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L64) | UE 找到管理器，查出当前阶段为空，再带上你传的目标阶段，调用 `CanChangeInitState`。 |
| ③ 回到电源 | [手写第 47～53 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L47) | 当前为空，目标是 `Spawned`，`GetOwner()` 又找到了灯 A，所以返回 `true`。 |
| ④ 回到 UE | [UE 第 84 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L84) | `if (!true)` 等于 `if (false)`，跳过第 88 行的 `return false;`。 |
| 左下方绿线 | [UE 第 95～98 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L95) → [管理器第 809 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkComponentManager.cpp#L809) | 电源沿用 [HandleChangeInitState 的空实现](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Public/Components/GameFrameworkInitStateInterface.h#L50)，接着管理器把灯 A 的 `LampPower` 阶段记为 `Spawned`。 |

图里的红线是假设判断返回 `false` 时的走法。本次请求会在 [UE 第 88 行](D:/ue5/Epic%20Games/UE_5.6/Engine/Plugins/Runtime/ModularGameplay/Source/ModularGameplay/Private/Components/GameFrameworkInitStateInterface.cpp#L88) 结束，跳过写入，阶段仍为空。

## 到第 06 步为止，灯为什么还没亮？

电源的 `return true;` 回答的是“电源有没有挂在灯 A 上”。这个判断还没有读取 `bHasPower`。

| 看哪个值 | 此时的结果 |
|---|---|
| 管理器中灯 A 的 `LampPower` | `Spawned`，组件已生成 |
| 电源里的 `bHasPower` | `false`，还没电 |
| 灯的点光源 | 仍然关着，[构造函数第 23 行](../Source/LyraGame/Tests/InitStateLamp.cpp#L23) 把它设成了不可见 |

到这里，电源的 `BeginPlay()` 就执行完了。
