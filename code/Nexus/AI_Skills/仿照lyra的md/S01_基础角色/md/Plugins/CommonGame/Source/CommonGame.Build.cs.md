# CommonGame.Build.cs · 通用游戏插件的依赖

[S01 操作首页](../../../00_从蓝图新建角色.md)

项目文件为 [Plugins/CommonGame/Source/CommonGame.Build.cs](../../../../../../../Plugins/CommonGame/Source/CommonGame.Build.cs)。Lyra 对照路径为 `Plugins/CommonGame/Source/CommonGame.Build.cs`。

## 它在角色中负责什么

让 CommonGame 可以使用引擎游戏实例。

## 数据从哪里来

构建工具提供 Target。Core、CoreUObject 和 Engine 分别提供基础类型、对象反射和 UGameInstance。

## 从这里接着看

从 Public/CommonGameInstance.h 开始阅读，不用修改这份构建规则。

[CommonGame.uplugin](../CommonGame.uplugin.md) · [CommonGameInstance.h](Public/CommonGameInstance.h.md)

