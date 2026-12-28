# 蓝图为什么能调用开关

[看源码](../../../../Source/LyraGame/Tests/HeroLightDemoComponent.h) · [返回接线图](../../../00_按住F亮灯_松开灭灯.md)

`UPawnComponent` 让开关可以挂在角色上。`BlueprintSpawnableComponent` 让你能从「添加组件」找到它。`DisplayName` 决定搜索时显示的名字 **Hero Light Demo**。

`BlueprintCallable` 把两个方法公开给蓝图。`TurnLightOn()` 和 `TurnLightOff()` 都没有额外入参，也不返回值。蓝图里的 Target 接开关组件，因为它决定调用哪一个对象的方法。

`LightRequest` 保存请求，让开灯函数执行完之后灯仍然存在。具体的两次调用在 [实现文件](HeroLightDemoComponent.cpp.md) 里。
