# 为什么 Lyra 不继承类，而我要继承 Subsystem

> 记录时间：2026-12-22
> 你的疑问："Lyra 的 LyraGameplayTags.cpp 没继承任何类，宏也执行了。为什么我要继承 UGameInstanceSubsystem？我要改成 Lyra 那种。"

## 一、先分清两件事

你混在一起了：

| 事情 | 是什么 | 要不要继承类 |
| --- | --- | --- |
| **① 注册标签** | `UE_DEFINE_GAMEPLAY_TAG_*` 宏 | **不要**，宏自动执行 |
| **② 执行测试代码** | `AddTag` / `HasTag` / `UE_LOG` | **要**，需要有个函数跑它 |

Lyra 的 `LyraGameplayTags.cpp` **只有①（注册）**，没有②（执行逻辑），所以它不继承任何类。

你的 `GameplayTagsAutoTester.cpp` **既有①又有②**——注册标签 + 在 `Initialize()` 里跑测试代码。继承 Subsystem 是为了**②**，不是为了①。

## 二、为什么注册标签不用继承类

```cpp
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_State_Alive, "State.Alive");
```

这行宏展开后是一个**全局变量**（`FNativeGameplayTag` 对象）。全局变量在模块加载时自动构造，不需要任何类、任何函数、任何对象。

所以 Lyra 的标签文件里几十行宏，就是几十个全局变量，模块一加载就全注册好了。**跟继承没有任何关系。**

## 三、为什么执行测试代码要继承类

你的测试代码：

```cpp
MyTags.AddTag(TAG_State_Alive);
UE_LOG(...);
```

这两行**不会自己执行**。它们必须写在某个函数里，而那个函数必须被某个东西调用。

你选择了 Subsystem 的 `Initialize()`——引擎自动调用它，所以代码能跑。

```text
注册标签（宏）      → 模块加载时自动跑，不需要类
执行测试代码（函数） → 需要引擎调用，所以要继承 Subsystem 拿到 Initialize()
```

**一句话**：继承 Subsystem 不是为了"注册标签"，是为了"让测试代码有个自动执行的入口"。

## 四、改成 Lyra 那种：拆成两部分

Lyra 的做法是**标签定义单独成文件**，只做注册，不写测试逻辑。你可以照搬：

### 4.1 新建 `NexusGameplayTags.h`（声明）

```cpp
#pragma once
#include "NativeGameplayTags.h"

namespace NexusGameplayTags
{
    NEXUS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Alive);
}
```

### 4.2 新建 `NexusGameplayTags.cpp`（定义）

```cpp
#include "NexusGameplayTags.h"

namespace NexusGameplayTags
{
    UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Alive, "State.Alive", "存活状态");
}
```

这两个文件**不继承任何类**，就是 Lyra 那种。宏在模块加载时自动注册。

### 4.3 测试代码怎么办

拆开后，你的 `GameplayTagsAutoTester` 只保留测试逻辑，标签改用 namespace 里的：

```cpp
#include "NexusGameplayTags.h"

// 用 namespace 里的标签
MyTags.AddTag(NexusGameplayTags::State_Alive);
UE_LOG(LogTemp, Warning, TEXT("有吗？%s"),
    MyTags.HasTag(NexusGameplayTags::State_Alive) ? TEXT("有") : TEXT("无"));
```

## 五、三种"改成 Lyra 那种"的程度

| 程度 | 做法 | 还要 Subsystem 吗 |
| --- | --- | --- |
| **只学标签组织** | 标签挪到 namespace + h/cpp 配对 | 要，因为还要跑测试代码看日志 |
| **不要测试代码** | 只留标签定义文件，删掉 Tester | 不要，注册标签不需要类 |
| **完全照搬 Lyra** | 标签定义 + 一个用标签的类（Lyra 用组件） | 看那个类是什么 |

**关键**：如果你的目的只是"注册一个标签让蓝图能选到"，那**根本不需要 Subsystem**，只要一个写宏的 `.cpp` 就够了。

Subsystem 是你为了"自动跑测试代码、打印日志"加的。Lyra 的标签文件没这需求，所以不继承。

## 六、一句话总结

- Lyra 不继承类，因为它那个文件**只注册标签**（宏自动执行，不需要类）
- 你继承 Subsystem，是为了**让测试代码自动执行**（拿 Initialize() 当入口）
- 注册 ≠ 执行，两件事
- 想改成 Lyra 那种：把标签定义挪到 namespace + h/cpp 配对，不继承任何类
- 如果不要测试代码，Subsystem 整个可以删——注册标签不需要它

---

*本文件记录的是 2026-12-22 的概念答疑，基于 LyraStarterGame 5.6 源码。*
