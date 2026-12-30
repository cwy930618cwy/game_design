# 注册插件模块

[回到第 06 课](../../../../../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../../../../../课堂记录/00_课堂目录.md)

**文件位置**　`Plugins/ModularGameplayActors/Source/ModularGameplayActors/Private/ModularGameplayActorsModule.cpp`

宏把模块名 ModularGameplayActors 与默认模块实现配对。UE 加载插件时使用这份实现。

```cpp
#include "Modules/ModuleManager.h"

// 让 UE 用默认模块实现加载 ModularGameplayActors。
IMPLEMENT_MODULE(FDefaultModuleImpl, ModularGameplayActors);
```

该名字需要和 .uplugin 的 Modules 项、Build.cs 的类名一致。角色行为写在 ModularCharacter.cpp。

[下载本课配套源码](../../../../../课堂记录/配套/06_ModularGameplayActors.zip)

