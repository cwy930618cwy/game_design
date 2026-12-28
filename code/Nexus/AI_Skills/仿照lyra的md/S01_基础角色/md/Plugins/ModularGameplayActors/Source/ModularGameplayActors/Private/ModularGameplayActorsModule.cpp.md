# ModularGameplayActorsModule.cpp · 注册角色插件模块

[S01 操作首页](../../../../../00_从蓝图新建角色.md)

项目文件为 [Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameplayActorsModule.cpp](../../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameplayActorsModule.cpp)。Lyra 对照路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameplayActorsModule.cpp`。

## 它在角色中负责什么

插件启用后，引擎通过这个入口找到 ModularGameplayActors。

## 数据从哪里来

FDefaultModuleImpl 提供默认的模块加载和卸载行为。第二个参数与插件描述中的 Name 相同。

## 从这里接着看

模块入口没有为角色添加组件，具体登记发生在 PreInitializeComponents。

[ModularGameplayActors.uplugin](../../../ModularGameplayActors.uplugin.md) · [ModularCharacter.cpp](ModularCharacter.cpp.md)

