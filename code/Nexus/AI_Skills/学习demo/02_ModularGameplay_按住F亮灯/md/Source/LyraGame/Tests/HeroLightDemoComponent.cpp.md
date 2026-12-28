# 按下和松开分别发生什么

[看源码](../../../../Source/LyraGame/Tests/HeroLightDemoComponent.cpp) · [返回接线图](../../../00_按住F亮灯_松开灭灯.md)

| 谁触发 | 调用哪个方法 | 结果 |
| --- | --- | --- |
| F 键按下 | `TurnLightOn()` | 用角色找到管理器，申请一批灯 |
| F 键松开 | `TurnLightOff()` | 释放这份请求，收回这批灯 |
| 角色离开关卡 | `EndPlay(EndPlayReason)` | UE 传入离场原因。即使玩家还按着 F，也会执行关灯 |

`GetOwner()` 返回挂着开关的玩家角色。`GetForActor` 用这个角色找到管理器。真正决定谁能收到灯的是 `AddComponentRequest` 的第一个参数 `AModularCharacter::StaticClass()`。

第二个参数来自 [DemoPointLightComponent.h](DemoPointLightComponent.h.md)，告诉管理器要创建什么组件。返回的句柄保存在 [开关头文件](HeroLightDemoComponent.h.md) 的成员变量里。
