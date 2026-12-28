# 灯为什么在角色头顶

[看源码](../../../../Source/LyraGame/Tests/DemoPointLightComponent.h) · [返回接线图](../../../00_按住F亮灯_松开灭灯.md)

这个类继承 UE 自带的 `UPointLightComponent`。开灯时，组件管理器替每个符合条件的角色创建一份，挂到角色的根组件上。构造函数的 `ObjectInitializer` 由 UE 传入。

| 调用 | 传入的值 | 看见的效果 |
| --- | --- | --- |
| `SetMobility` | `Movable` | 角色移动时灯也能移动 |
| `SetRelativeLocation` | `(0, 0, 130)` | 从角色胶囊体中心向上 130 厘米 |
| `SetLightColor` | 红 0.05、绿 0.35、蓝 1.0 | 光偏蓝 |
| `SetCastShadows` | `false` | 这盏示例灯不投射阴影 |

这些方法都直接修改灯的设置，无需接收返回值。决定什么时候加灯的是 [开关组件](HeroLightDemoComponent.cpp.md)。
