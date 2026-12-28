# 第 04 课答疑 · 为什么写完 LyraGame.Build.cs 就写 LyraGameModule.cpp？

先想一下，假如第 03 课写完就停了，你的 `Source/LyraGame/` 文件夹里有什么？

只有一份 `LyraGame.Build.cs`。它列出了 `Core`、`Engine`、`CommonGame` 等依赖。**你已经告诉构建工具怎么编译 LyraGame，但这个文件夹里连一行自己的 C++ 都还没有。**

所以我把第 04 课安排在这里。趁你还记得 `LyraGame` 这个名字，先写最小的一份 C++，告诉 UE **加载这个模块时，该创建哪个类的对象**。以后写的角色、相机、输入代码都可以放进这个模块。

这是教学顺序。你也可以先写角色，之后再补模块入口。第 03 课的 C# 不会去调用第 04 课的 C++。

## 直接把你写的两个文件放在一起看

[左边打开 LyraGame.Build.cs](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs) · [右边打开 LyraGameModule.cpp](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameModule.cpp) · [放大看图](04_编译和注册同一个LyraGame.png)

![第 03 课提供构建规则，第 04 课提供模块实现。两边的名字都是 LyraGame，第四课使用的头文件来自第三课声明的 Core。](04_编译和注册同一个LyraGame.png)

### 第一处联系 · 上节课写的 Core，今天就用上了

在 [第 03 课第 19 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L19)，你给 `LyraGame` 加了一个依赖 `"Core"`。在 [第 04 课第 1 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameModule.cpp#L1)，你写了这句。

```cpp
// 这里用到的头文件就放在 UE 的 Core 模块里。
#include "Modules/ModuleManager.h"
```

点开 [UE 里的 ModuleManager.h](D:/ue5/Epic%20Games/UE_5.6/Engine/Source/Runtime/Core/Public/Modules/ModuleManager.h)，看它的真实位置。

```text
Engine/Source/Runtime/Core/Public/Modules/ModuleManager.h
                      ↑           ↑
              第 03 课的依赖      第 04 课 include 的路径
```

现在就能解释这两行了。第 03 课声明要用 **哪个模块**，第 04 课明确要用这个模块里的 **哪个头文件**。

### 第二处联系 · 上节课叫 LyraGame，今天给它配上 C++ 实现

你在 [第 03 课第 5 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGame.Build.cs#L5) 写的 `class LyraGame : ModuleRules` 是给构建工具看的 C# 规则类。再看 [第 04 课第 9 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameModule.cpp#L9)。

```cpp
// 读前两个参数就够了。加载 LyraGame 模块时，创建 FLyraGameModule 对象。
IMPLEMENT_PRIMARY_GAME_MODULE(FLyraGameModule, LyraGame, "LyraGame");
```

从中间往左读。

| 先看哪里 | 它回答了什么 |
| --- | --- |
| 第二个参数 `LyraGame` | 要登记哪个模块？就是前面几课一直写的 `LyraGame`。 |
| 第一个参数 `FLyraGameModule` | 加载它时创建哪个 C++ 类的对象？就是你在[同文件第 4 行](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameModule.cpp#L4)定义的类。 |

这就是“注册”的意思。宏在编译时展开成代码，把模块名和创建对象的方法关联起来。**如果只保留上面那个空类，删掉最后一行，C++ 仍然有这个类，但缺少了告诉 UE 怎样创建这个模块的入口。**

## 它里面是空的，到底做了什么？

看这个简化顺序。下面的后两步发生在 UE 加载模块时。

```text
第 03 课   构建工具读取规则，安排编译 LyraGame 目录里的 C++ 文件
              ↓ 其中就有第 04 课的 LyraGameModule.cpp
第 04 课   最后一行生成模块入口，绑定 LyraGame 和 FLyraGameModule
              ↓ UE 加载 LyraGame 时
UE 引擎    创建 FLyraGameModule 对象
              ↓
UE 引擎    调用这个对象的 StartupModule()，本课沿用默认的空实现
```

空的是“启动时额外做什么”。[第 9 行的注册代码](../../../../学习仿照lyra项目/Source/LyraGame/LyraGameModule.cpp#L9) 已经写在类外面了。这里不生成角色，也不负责让角色移动。

**以后再写一个 `LyraCharacter.cpp`，还要把这两份文件再写一次吗？** 不用。只要角色仍属于 `LyraGame`，它就共用现有的构建规则和模块入口。将来角色用到了新的依赖，再回第 03 课的文件里补上模块名就行。

[回到第 04 课](../从零开始/04_UE怎么找到游戏主模块_LyraGameModule.cpp.md) · [学习目录](../../../00_学习目录.md)
