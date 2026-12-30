# 00 · 从空文件写出 AInitStateLamp

[学习目录](./学习目录.md)

**今天只新建一个文件，名字叫 `InitStateLamp.h`。** 等会儿写在这个文件里的类才叫 `AInitStateLamp`。

| 你在哪儿 | 你要打什么 |
|---|---|
| Rider 的「新建文件」输入框 | `InitStateLamp.h` |
| 文件里的 C++ 类名 | `AInitStateLamp` |

## 1. 先找到手写的位置

在 Rider 左侧展开 `07_GameFramework_通电后亮灯_一步一步写`。里面有两个叫 `Tests` 的文件夹，认准最外层的 `Source`。

```text
07_GameFramework_通电后亮灯_一步一步写
├── md                          ← 这里是教程
└── Source                      ← 从这里往下找
    └── LyraGame
        └── Tests               ← 在这里点右键
            └── InitStateLamp.h ← 你要创建的第一个文件
```

右键 [Source/LyraGame/Tests](../Source/LyraGame/Tests/)，选「新建 → 文件」，输入 `InitStateLamp.h`，回车。用普通文件就行，今天只写这个头文件。

如果 Rider 里看不到这层目录，直接从资源管理器打开这个位置。

```text
E:\ue5\game_design\code\Nexus\AI_Skills\学习demo\07_GameFramework_通电后亮灯_一步一步写\Source\LyraGame\Tests
```

## 2. 在空文件里，先写这四行

```cpp
// 同一个头文件被多次包含时，只展开一次。
#pragma once

// 引入 UE 的基础类型和宏。
#include "CoreMinimal.h"

// 下一段要继承 AActor，在这里引入它的定义。
#include "GameFramework/Actor.h"

// UE 根据当前头文件名生成的配套文件，放在所有 include 的最后。
#include "InitStateLamp.generated.h"
```

现在你只有一个头文件，**灯类还没写出来**。`InitStateLamp.generated.h` 将来由 UE 的构建工具生成，不需要自己再建一个文件。

## 3. 接在刚才的代码下面，写出灯类

```cpp
// 定义一种能放到关卡里的 Actor，名字叫 AInitStateLamp。
UCLASS()
class LYRAGAME_API AInitStateLamp : public AActor
{
    // 让 UE 为这个类生成的代码接入这里。
    GENERATED_BODY()
};
```

你刚才问的 `AInitStateLamp` 就在这一行里。

```text
class LYRAGAME_API AInitStateLamp : public AActor
                   └─────┬──────┘          └──┬──┘
                      你取的类名              UE 的父类
```

- `class` 表示你要定义一个类。`LYRAGAME_API` 是项目里 `LyraGame` 模块的导出宏。
- `: public AActor` 表示这盏灯继承 UE 的 `AActor`，可以作为一个对象放进关卡。
- `AInitStateLamp` 开头的 `A` 是 UE 对 Actor 派生类的命名前缀。这里沿用原例的文件名 `InitStateLamp.h`，文件名前面没有 `A`。
- `UCLASS()` 标记这个类需要 UE 的反射支持。`GENERATED_BODY()` 放在大括号里面，最后的 `};` 结束整个类。

## 4. 保存，到这里就停

现在你定义了**一种灯**。还没有给它装点光源，也没有在关卡里放出实例。今天不用创建 `.cpp`，也不用打开蓝图。

`07` 是手写练习目录，主工程不会自动编译这里的文件。暂时看不到生成的头文件是正常的。

写好后可以直接说「检查第 00 步」。下一步才在这个类里加 `Light`。

[下一步 · 给这盏灯装上点光源](./01_先创建一盏关着的灯.md)
