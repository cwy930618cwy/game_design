# 注册主游戏模块

[回到第 06 课](../../课堂记录/06_写出第一个C++角色类.md) · [课堂目录](../../课堂记录/00_课堂目录.md)

**文件位置**　`Source/Myra/Myra.cpp`

IMPLEMENT_PRIMARY_GAME_MODULE 把主模块实现、模块名和游戏名称交给 UE。

```cpp
#include "Myra.h"
#include "Modules/ModuleManager.h"

// 注册向导生成的主游戏模块。
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Myra, "Myra");
```

此文件由向导生成。这里不需要写角色构造函数，也无需另建 LyraGame 模块。

[Myra 项目描述](../../Myra.uproject.md)

