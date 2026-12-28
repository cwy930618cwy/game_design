# ModularGameplayActors.Build.cs · 可扩展角色插件的依赖

[S01 操作首页](../../../../00_从蓝图新建角色.md)

项目文件为 [Plugins/ModularGameplayActors/Source/ModularGameplayActors/ModularGameplayActors.Build.cs](../../../../../../../../Plugins/ModularGameplayActors/Source/ModularGameplayActors/ModularGameplayActors.Build.cs)。Lyra 对照路径为 `Plugins/ModularGameplayActors/Source/ModularGameplayActors/ModularGameplayActors.Build.cs`。

## 它在角色中负责什么

构建 ModularGameplayActors 时声明角色和组件管理器所需的模块。

## 数据从哪里来

Engine 提供 ACharacter，ModularGameplay 提供 UGameFrameworkComponentManager。Target 由构建工具传入。

## 从这里接着看

从类声明找到父类，再查实现文件中对管理器的调用。

[ModularGameplayActors.uplugin](../../ModularGameplayActors.uplugin.md) · [ModularCharacter.h](Public/ModularCharacter.h.md) · [ModularCharacter.cpp](Private/ModularCharacter.cpp.md)

